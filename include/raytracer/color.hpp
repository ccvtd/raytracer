// color.hpp
#pragma once

#ifdef __CUDACC__
#include <cuda_runtime.h>
#endif

#ifdef __CUDACC__
#define HOST_DEVICE __host__ __device__
#else
#define HOST_DEVICE
#endif


namespace raytracer {


struct Color {
    float r;
    float g;
    float b;
    float _pad = 0;

    HOST_DEVICE Color() : r(0), g(0), b(0) {}
    HOST_DEVICE inline Color(float red, float green, float blue) : r(red), g(green), b(blue) {}
    
    HOST_DEVICE inline Color operator*(float f) const noexcept {
        return {r*f, g*f, b*f};
    }

    HOST_DEVICE inline Color operator*(const Color& c) const noexcept {
        return {r*c.r, g*c.g, b*c.b};
    }

    HOST_DEVICE inline Color operator+(const Color& c) const noexcept {
        return {r+c.r, g+c.g, b+c.b};
    }

    HOST_DEVICE friend inline Color operator*(float f, const Color& c) noexcept {
        return c * f;
    }

    HOST_DEVICE inline Color& operator*=(float f) noexcept {
        r *= f;
        g *= f;
        b *= f;
        return *this;
    }
};

} // namespace raytracer

