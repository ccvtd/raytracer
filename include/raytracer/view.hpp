// view.hpp
#pragma once

#include <fstream>
#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
#include "point3D.hpp"
#include "vector3D.hpp"
#include "sphere.hpp"
#include "plane.hpp"

#include "hit.hpp"

#define MAX_SPHERE 1000
#define BLOCK_SIZE_XY 16
#define FOV_Y 45.0 // vertical FOV in degrees

namespace raytracer {


static constexpr float MAX_DIST = 1e8f;


class View {

    int width = 0;                      // width of the windows
    int height = 0;                     // height of the windows
    Point3D light_pos = {0, 0, 0};      // light position
    Point3D pos = {0, 0, 0};            // camera position
    Vector3D dir = {1, 0, 0};           // camera direction (normalized)
    std::vector<unsigned char> data;    // RGB pixels array
    static constexpr int channels = 3;

    std::vector<Sphere> spheres;        // spheres in the scene
    std::vector<Plane> planes;          // planes in the scene


    // GPU
    unsigned char* d_data = nullptr;
    Sphere *d_spheres = nullptr;
    Plane *d_planes = nullptr;

    public:

    View() {}

    View(int width, int height, Point3D position, Vector3D direction, Point3D light_position) : 
    width(width), height(height), light_pos(light_position), pos(position) {
        dir = normalize(direction);
        data.resize(width*height*channels);
    }

    int get_width() const { return width; }
    int get_height() const { return height; }
    Point3D get_pos() const { return pos; }
    Vector3D get_dir() const { return dir; }
    std::vector<Sphere> get_spheres() const { return spheres; }
    std::vector<Plane> get_planes() const { return planes; }

    void set_pos(Point3D position) { pos = position; }
    void set_dir(Vector3D direction) { dir = direction; }

    unsigned char* get_data() { return data.data(); }

    void init(int view_width, int view_height, Point3D position, Vector3D direction, Point3D light_position) {
        width = view_width;
        height = view_height;
        pos = position;
        light_pos = light_position;
        dir = normalize(direction);
        data.resize(width*height*channels);
    }

    void render();


    void save_view() const;


    void add_plane(std::unique_ptr<Plane> plane) {
        planes.push_back(*plane.get());
    }

    void add_sphere(std::unique_ptr<Sphere> sphere) {
        spheres.push_back(*sphere.get());
    }

    
    private:
    void write_ppm() const {
        std::ofstream img("output.ppm", std::ios::binary);
    
        if (!img.is_open()) {
            std::cerr << "Error: could not open output.ppm for writing\n";
            return;
        }

        img << "P6\n" << width << " " << height << "\n255\n";
        img.write(reinterpret_cast<const char*>(data.data()), width * height * channels);

        if (!img) {
            std::cerr << "Error: failed writing PPM data (disk full?)\n";
        }
    }
    
};

} // namespace raytracer

