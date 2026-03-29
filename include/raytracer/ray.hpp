// ray.hpp
#pragma once

#ifdef __CUDACC__
#include <cuda_runtime.h>
#endif
#include "point3D.hpp"
#include "vector3D.hpp"

#ifdef __CUDACC__
#define HOST_DEVICE __host__ __device__
#else
#define HOST_DEVICE
#endif

namespace raytracer {

struct Ray {

    Point3D org; // origin
    Vector3D d; // direction

    HOST_DEVICE Ray(const Point3D& origin, const Vector3D& vect) : org(origin), d(vect) {}

};

} // namespace raytracer

