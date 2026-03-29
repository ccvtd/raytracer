#include <cassert>
#include <cmath>
#include "raytracer/vector3D.hpp"

using namespace raytracer;

void test_normalize() {
    Vector3D v{3,0,0};
    Vector3D n = normalize(v);

    assert(std::abs(n.dx - 1.0f) < 1e-6);
}
