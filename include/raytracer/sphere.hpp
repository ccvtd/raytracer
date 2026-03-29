// sphere.hpp
#pragma once

#ifdef __CUDACC__
#include <cuda_runtime.h>
#endif
#include "point3D.hpp"
#include "vector3D.hpp"
#include "ray.hpp"
#include "color.hpp"

#ifdef __CUDACC__
#define HOST_DEVICE __host__ __device__
#else
#define HOST_DEVICE
#endif


namespace raytracer {

class Sphere {
    Point3D center;
    Color color;
    float radius;

    public:

    HOST_DEVICE Sphere() {}


    HOST_DEVICE Sphere(Point3D center, float radius, Color color) : center(center), color(color), radius(radius) {}

    HOST_DEVICE const Color& getColor() const { return color; }
    
    // return the smallest depth at which the ray intersected the shape
    HOST_DEVICE float intersect(const Ray ray) const {
        float a = ray.d * ray.d;
        float b = 2*((ray.org - center)*ray.d);
        float c = ((ray.org - center)*(ray.org - center)) - radius*radius;

        float disc = b*b - 4*a*c;
        if (disc < 0) return -1; // avoid computing sqrtf if not needed: better performances
        float sq = sqrtf(disc);

        float t1 = (-b - sq) / (2*a);
        float t2 = (-b + sq) / (2*a); // always > t1

        // same as the if-else statement below
        return (t1 < 0 && t2 < 0) ? -1.0f : (t1 < 0 ? t2 : t1);

        /*
        if(t1 < 0 && t2 < 0)
            return -1.0f;
        else if(t1 < 0)
            return t2;
        else
            return t1;
        */
    }

    // return the normal of the shape
    HOST_DEVICE Vector3D get_normal(const Point3D point) const {
        return point-center;
    }

};

} // namespace raytracer

