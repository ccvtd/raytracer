#include <cassert>
#include <cmath>
#include "raytracer/plane.hpp"
#include "raytracer/ray.hpp"

using namespace raytracer;

void test_plane_hit() {
    Plane p({0,0,0}, {0,1,0}, Color(1,1,1));
    Ray r({0,-1,0}, {0,1,0});

    float t = p.intersect(r);

    assert(std::abs(t - 1.0f) < 1e-4);
}

void test_plane_parallel() {
    Plane p({0,0,0}, {0,1,0}, Color(1,1,1));
    Ray r({0,1,0}, {1,0,0});

    float t = p.intersect(r);

    assert(t == -1);
}
