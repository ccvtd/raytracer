// hit.hpp — compiled by both g++ and nvcc
#pragma once
#include "ray.hpp"
#include "sphere.hpp"
#include "plane.hpp"
#include "color.hpp"

namespace raytracer {


enum class ShapeType { NONE, SPHERE, PLANE };

/* 
Determines the closest intersection between a ray and the shapes (spheres and planes).
Update the color, shape id, and type of the closest shape hit by the ray.
*/ 
HOST_DEVICE inline void hit_shapes(const Ray& ray, const Sphere* spheres, int n_spheres, const Plane*  planes,  int n_planes,
                Color& f_color, int& shape_id, ShapeType& shape_type, float& t, float depth_max) {
    
    // find the closest sphere hit by the ray
    for(int i = 0; i < n_spheres; i++) {
        float new_t = spheres[i].intersect(ray);
        bool closer = (new_t > 0) && (new_t < t) && (new_t < depth_max);
        t = closer ? new_t : t;
        f_color = closer ? spheres[i].getColor() : f_color;
        shape_id = closer ? i : shape_id;
        shape_type = closer ? ShapeType::SPHERE : shape_type;
    }

    // find the closest plane hit by the ray
    for(int i = 0; i < n_planes; i++) {
        float new_t = planes[i].intersect(ray);
        bool closer = (new_t > 0) && (new_t < t) && (new_t < depth_max);
        t = closer ? new_t : t;
        f_color = closer ? planes[i].getColor() : f_color;
        shape_id = closer ? i : shape_id;
        shape_type = closer ? ShapeType::PLANE : shape_type;
    }
}

} // namespace raytracer
