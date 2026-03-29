// plane.hpp
#pragma once

#ifdef __CUDACC__
#include <cuda_runtime.h>
#endif
#include "point3D.hpp"
#include "vector3D.hpp"
#include "color.hpp"
#include "ray.hpp"


#ifdef __CUDACC__
#define HOST_DEVICE __host__ __device__
#else
#define HOST_DEVICE
#endif



namespace raytracer {

class Plane {
    Point3D a; // one point of the plane
    Vector3D n; // normal
    Color color;

    public:

    HOST_DEVICE Plane() {}

    HOST_DEVICE Plane(Point3D a, Vector3D n, Color color) : a(a), n(n), color(color) {}

    HOST_DEVICE const Color& getColor() const { return color; }

    // return the smallest depth at which the ray intersected the shape
    HOST_DEVICE float intersect(const Ray ray) const { 
        if(ray.d*n == 0) return -1;

        return (a-ray.org)*n / (ray.d*n); 
    }

    // return the normal of the shape
    HOST_DEVICE Vector3D get_normal() const {
        return n;
    }


};

} // namespace raytracer
