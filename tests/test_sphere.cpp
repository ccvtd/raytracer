#include <cassert>
#include <cmath>
#include "raytracer/sphere.hpp"
#include "raytracer/ray.hpp"

using namespace raytracer;

void test_sphere_hit() {
    Sphere s({0,0,0}, 1.0f, Color(1,0,0));
    Ray r({0,0,-5}, {0,0,1});

    float t = s.intersect(r);

    assert(std::abs(t - 4.0f) < 1e-4);
}

void test_sphere_miss() {
    Sphere s({0,0,0}, 1.0f, Color(1,0,0));
    Ray r({0,0,-5}, {0,1,0});

    float t = s.intersect(r);

    assert(t == -1);
}

