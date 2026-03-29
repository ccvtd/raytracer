// point3D.hpp
#pragma once

#ifdef __CUDACC__
#include <cuda_runtime.h>
#endif
#include "vector3D.hpp"


#ifdef __CUDACC__
#define HOST_DEVICE __host__ __device__
#else
#define HOST_DEVICE
#endif


namespace raytracer {

struct Point3D {
    float x;
    float y;
    float z;
    float _pad = 0;

    HOST_DEVICE Point3D() = default;
    HOST_DEVICE inline Point3D(float x, float y, float z) : x(x), y(y), z(z) {}

    // operator overloading

    HOST_DEVICE inline Vector3D operator-(const Point3D& other) const noexcept {
        return Vector3D(x-other.x, y-other.y, z-other.z);
    }

    HOST_DEVICE inline Point3D operator+(const Vector3D& v) const noexcept {
        return Point3D(x+v.dx, y+v.dy, z+v.dz);
    }

    HOST_DEVICE friend inline Point3D operator+(const Vector3D& v, const Point3D& p) noexcept {
        return p + v;
    }
    
    HOST_DEVICE inline Point3D& operator+=(const Vector3D& v) noexcept {
        x += v.dx;
        y += v.dy;
        z += v.dz;
        return *this;
    }

};

} // namespace raytracer

