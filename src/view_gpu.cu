#include "raytracer/view.hpp"
#include <cuda_runtime.h>


#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb/stb_image_write.h"

#pragma GCC diagnostic pop


#include "raytracer/ray.hpp"


using namespace raytracer;


__global__ void update_kernel(int width, int height, int channels, 
        Sphere* spheres, Plane* planes, int n_spheres, int n_planes, 
        unsigned char *data, Point3D pos, Point3D light_pos,
        float tan_fov_y, float aspect, Vector3D forward, Vector3D right, Vector3D up_vec, bool use_shared) {

    // small performance improvement
    extern __shared__ unsigned char shared_buf[];
    Sphere* s_spheres;

    // Choose shared memory if the cache is large enough. Improve performances
    // All threads will execute the same branch
    if (use_shared) {
        s_spheres = reinterpret_cast<Sphere*>(shared_buf);
        // load into shared memory
        int tid = threadIdx.y * blockDim.x + threadIdx.x;
        int block_size = blockDim.x * blockDim.y;
        for (int i = tid; i < n_spheres; i += block_size)
            s_spheres[i] = spheres[i];

        __syncthreads();
    } else {
        s_spheres = spheres;  // use global memory
    }

    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= width || y >= height) return;

    int data_id = (y * width + x) * channels;

    // Normalized device coordinates in [-1, 1]
    float ndc_x = (2.0f * (x + 0.5f) / width - 1.0f);
    float ndc_y = (1.0f - 2.0f * (y + 0.5f) / height);
    
    // Scale by FOV (aspect ratio applied to X only)
    float screen_x = ndc_x * tan_fov_y * aspect;
    float screen_y = ndc_y * tan_fov_y;
    
    // Create ray
    Vector3D ray_dir = normalize(forward + screen_x * right + screen_y * up_vec);
    Ray ray(pos, ray_dir);
    
    float t = MAX_DIST;
    Color f_color(0,0,0); // final color
    int shape_id = -1;
    ShapeType shape_type = ShapeType::NONE;

    hit_shapes(ray, s_spheres, n_spheres, planes, n_planes, f_color, shape_id, shape_type, t, MAX_DIST);
    
    // if the ray hit a shape
    if(shape_type != ShapeType::NONE) {

        Point3D hit_point(pos + t*ray_dir);
        Vector3D light_dir = hit_point-light_pos;

        Vector3D point_normal; // N
        if (shape_type == ShapeType::SPHERE) {  // If the the ray hit a sphere
            point_normal = normalize(s_spheres[shape_id].get_normal(hit_point));
        } else if (shape_type == ShapeType::PLANE) {  // If the ray hit a plane
            point_normal = normalize(planes[shape_id].get_normal());
        }
        
        Vector3D hit_to_light = normalize(-light_dir); // L
        Point3D shadow_origin = hit_point + point_normal * 0.1; // offset
        Ray shadow_ray(shadow_origin, hit_to_light);

        float depth_shadow = MAX_DIST;

        float light_dist_sq = (hit_point.x-light_pos.x)*(hit_point.x-light_pos.x) +
                            (hit_point.y-light_pos.y)*(hit_point.y-light_pos.y) +
                            (hit_point.z-light_pos.z)*(hit_point.z-light_pos.z);
        float light_dist = sqrtf(light_dist_sq);

        Color ncolor;
        int shadow_id = -1;
        ShapeType shadow_type = ShapeType::NONE;

        hit_shapes(shadow_ray, s_spheres, n_spheres, planes, n_planes, ncolor, shadow_id, shadow_type, depth_shadow, light_dist);

        Vector3D view_dir = normalize(pos - hit_point);
        float visibility = point_normal*view_dir > 0.0f ? 1.0f : 0.0f;
        float a = fmaxf(hit_to_light * point_normal * visibility, 0.0f); 

        f_color *= a;

        // if shadows
        if(depth_shadow < MAX_DIST) {
            float attenuation = 1.0f - 1.0f / (1.0f + 0.0000001f * light_dist_sq);
            f_color *= attenuation;
        }
    }

    auto clamp = [](float x) {
        return fminf(fmaxf(x, 0.0f), 1.0f);
    };

    data[data_id]     = __float2uint_rn(clamp(f_color.r) * 255);
    data[data_id + 1] = __float2uint_rn(clamp(f_color.g) * 255);
    data[data_id + 2] = __float2uint_rn(clamp(f_color.b) * 255);
}


void View::render() {
    
    float aspect = float(width) / float(height);
    
    // Convert FOV to radians
    float fov_y_rad = FOV_Y * M_PI / 180.0f;
    float tan_fov_y = tan(fov_y_rad / 2.0f);
    
    Vector3D forward = normalize(dir);
    Vector3D world_up = (std::abs(forward.dy) > 0.99f) ? Vector3D{0, 0, 1} : Vector3D{0, 1, 0};
    Vector3D right = normalize(cross(forward, world_up));
    Vector3D up_vec = normalize(cross(right, forward));


    unsigned char* d_data = nullptr;
    Sphere *d_spheres = nullptr;
    Plane *d_planes = nullptr;
    int n_spheres = spheres.size();
    int n_planes = planes.size();

    cudaError_t err;
    // cudaEvent_t t0, t1;
    // cudaEventCreate(&t0);

    err = cudaMalloc(&d_data, width*height*channels * sizeof(unsigned char));
    if(err != cudaSuccess) {
        std::cerr << "Failed to allocate memory on gpu" << std::endl;
        exit(-1);
    }
    err = cudaMalloc(&d_spheres, n_spheres * sizeof(Sphere));
    if(err != cudaSuccess) {
        std::cerr << "Failed to allocate memory on gpu" << std::endl;
        cudaFree(d_data);
        exit(-1);
    }
    err = cudaMalloc(&d_planes, n_planes * sizeof(Plane));
    if(err != cudaSuccess) {
        std::cerr << "Failed to allocate memory on gpu" << std::endl;
        cudaFree(d_data);
        cudaFree(d_spheres);
        exit(-1);
    }

    cudaMemcpy(d_spheres, spheres.data(), n_spheres * sizeof(Sphere), cudaMemcpyHostToDevice);
    cudaMemcpy(d_planes, planes.data(), n_planes * sizeof(Plane), cudaMemcpyHostToDevice);


    dim3 block_size = {BLOCK_SIZE_XY, BLOCK_SIZE_XY, 1};

    dim3 grid_size = {
        (unsigned int) ceil((double) width / block_size.x), 
        (unsigned int) ceil((double) height / block_size.y),
        1
    };

    size_t shared_bytes = n_spheres * sizeof(Sphere)
                        + n_planes  * sizeof(Plane);

    // Verify it fits before launching
    int device;
    cudaGetDevice(&device);
    cudaDeviceProp prop;
    cudaGetDeviceProperties(&prop, device);
    bool use_shared = (shared_bytes <= prop.sharedMemPerBlock);
    if (!use_shared) {
        std::cerr << "Warning: scene too large for shared memory ("
                << shared_bytes << " > " << prop.sharedMemPerBlock
                << " bytes). Using global memory.\n";
        shared_bytes = 0;
    }

    // cudaEventRecord(t0);
    update_kernel<<<grid_size, block_size, shared_bytes>>>(width, height, channels, 
        d_spheres, d_planes, n_spheres, n_planes, 
        d_data, pos, light_pos,
        tan_fov_y, aspect, forward, right, up_vec, use_shared);

    err = cudaGetLastError();
    if (err != cudaSuccess) { 
        std::cerr << "Failed to launch a GPU kernel" << std::endl;
        cudaFree(d_data);
        cudaFree(d_spheres);
        cudaFree(d_planes);
        exit(-1);
    }
    
    cudaDeviceSynchronize();
    // cudaEventRecord(t1);

    cudaMemcpy(data.data(), d_data, width*height*channels * sizeof(unsigned char), cudaMemcpyDeviceToHost);

    cudaFree(d_data);
    cudaFree(d_spheres);
    cudaFree(d_planes);

    // float ms_kernel;
    // cudaEventElapsedTime(&ms_kernel, t0, t1);
    // std::cout << "kernel=" << ms_kernel << std::endl;
}


void View::save_view() const {

    if(stbi_write_png("output.png", width, height, channels, data.data(), width*channels) == 0) {
        std::cout << "Failed to write PNG output image.\n";
    } else {
        std::cout << "Image written.\n";
    }

    write_ppm();
}

