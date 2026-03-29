// vector3D.hpp
#pragma once

#ifdef __CUDACC__
#include <cuda_runtime.h>
#endif
#include <cmath>

#ifdef __CUDACC__
#define HOST_DEVICE __host__ __device__
#else
#define HOST_DEVICE
#endif

namespace raytracer {

struct Vector3D {
    float dx;
    float dy;
    float dz;
    float _pad = 0;

    HOST_DEVICE Vector3D() = default;
    HOST_DEVICE inline Vector3D(float dx, float dy, float dz) : dx(dx), dy(dy), dz(dz) {}
    
    // operator overloading:

    // dot product
    HOST_DEVICE inline float operator*(const Vector3D& other) const noexcept {
        return dx*other.dx + dy*other.dy + dz*other.dz;
    }

    HOST_DEVICE inline Vector3D operator/(float f) const noexcept {
        return {dx/f, dy/f, dz/f};
    }

    HOST_DEVICE inline Vector3D operator-() const noexcept {
        return {-dx, -dy, -dz};
    }

    HOST_DEVICE inline Vector3D operator*(float f) const noexcept {
        return {dx*f, dy*f, dz*f};
    }

    HOST_DEVICE friend inline Vector3D operator*(float f, const Vector3D& v) noexcept {
        return v * f;
    }

    HOST_DEVICE inline Vector3D& operator*=(float f) noexcept {
        dx *= f;
        dy *= f;
        dz *= f;
        return *this;
    }


    HOST_DEVICE inline Vector3D operator+(const Vector3D& other) const noexcept {
        return Vector3D(other.dx+dx, other.dy+dy, other.dz+dz);
    }

    HOST_DEVICE inline Vector3D& operator+=(const Vector3D& other) noexcept {
        dx += other.dx;
        dy += other.dy;
        dz += other.dz;
        return *this;
    }

    HOST_DEVICE friend Vector3D normalize(const Vector3D& v) {
        float len = std::sqrt(v.dx*v.dx + v.dy*v.dy + v.dz*v.dz);
        return { v.dx/len, v.dy/len, v.dz/len };
    }

    HOST_DEVICE friend Vector3D cross(const Vector3D& a, const Vector3D& b) {
        return {
            a.dy*b.dz - a.dz*b.dy,
            a.dz*b.dx - a.dx*b.dz,
            a.dx*b.dy - a.dy*b.dx
        };
    }
    
};


} // namespace raytracer
