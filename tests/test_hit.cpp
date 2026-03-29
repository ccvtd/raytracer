#include <cassert>
#include <cmath>
#include <vector>
#include "raytracer/view.hpp"

using namespace raytracer;



void test_hit_single_sphere() {
    View v;
    v.add_sphere(std::make_unique<Sphere>(
        Point3D{0,0,5}, 1.0f, Color(1,0,0)
    ));

    Ray ray({0,0,0}, {0,0,1});

    Color color(0,0,0);
    int shape_id = -1;
    ShapeType shape_type = ShapeType::NONE;
    float t = MAX_DIST;

    std::vector<Sphere> spheres = v.get_spheres();
    std::vector<Plane> planes = v.get_planes();

    hit_shapes(ray, spheres.data(), spheres.size(), planes.data(), planes.size(), color, shape_id, shape_type, t, MAX_DIST);

    assert(shape_type == ShapeType::SPHERE);        // sphere
    assert(shape_id == 0);
    assert(t > 0);
    assert(color.r == 1);
}


void test_hit_miss() {
    View v;

    Ray ray({0,0,0}, {1,0,0});

    Color color(0,0,0);
    int shape_id = -1;
    ShapeType shape_type = ShapeType::NONE;
    float t = MAX_DIST;

    std::vector<Sphere> spheres = v.get_spheres();
    std::vector<Plane> planes = v.get_planes();

    hit_shapes(ray, spheres.data(), spheres.size(), planes.data(), planes.size(), color, shape_id, shape_type, t, MAX_DIST);

    assert(shape_id == -1);
    assert(shape_type == ShapeType::NONE);
    assert(t == MAX_DIST);
}

void test_hit_closest_sphere() {
    View v;

    v.add_sphere(std::make_unique<Sphere>(
        Point3D{0,0,3}, 1.0f, Color(1,0,0) // closer
    ));

    v.add_sphere(std::make_unique<Sphere>(
        Point3D{0,0,6}, 1.0f, Color(0,1,0)
    ));

    Ray ray({0,0,0}, {0,0,1});

    Color color(0,0,0);
    int shape_id = -1;
    ShapeType shape_type = ShapeType::NONE;
    float t = MAX_DIST;

    std::vector<Sphere> spheres = v.get_spheres();
    std::vector<Plane> planes = v.get_planes();

    hit_shapes(ray, spheres.data(), spheres.size(), planes.data(), planes.size(), color, shape_id, shape_type, t, MAX_DIST);

    assert(shape_id == 0);
    assert(color.r == 1); // red (closest sphere)
}

void test_hit_sphere_vs_plane() {
    View v;

    v.add_plane(std::make_unique<Plane>(
        Point3D{0,0,10}, Vector3D{0,0,-1}, Color(0,1,0)
    ));

    v.add_sphere(std::make_unique<Sphere>(
        Point3D{0,0,5}, 1.0f, Color(1,0,0)
    ));

    Ray ray({0,0,0}, {0,0,1});

    Color color(0,0,0);
    int shape_id = -1;
    ShapeType shape_type = ShapeType::NONE;
    float t = MAX_DIST;

    std::vector<Sphere> spheres = v.get_spheres();
    std::vector<Plane> planes = v.get_planes();

    hit_shapes(ray, spheres.data(), spheres.size(), planes.data(), planes.size(), color, shape_id, shape_type, t, MAX_DIST);

    assert(shape_type == ShapeType::SPHERE); // sphere wins
}


void test_hit_depth_limit() {
    View v;

    v.add_sphere(std::make_unique<Sphere>(
        Point3D{0,0,5}, 1.0f, Color(1,0,0)
    ));

    Ray ray({0,0,0}, {0,0,1});

    Color color(0,0,0);
    int shape_id = -1;
    ShapeType shape_type = ShapeType::NONE;
    float t = MAX_DIST;

    std::vector<Sphere> spheres = v.get_spheres();
    std::vector<Plane> planes = v.get_planes();

    hit_shapes(ray, spheres.data(), spheres.size(), planes.data(), planes.size(), color, shape_id, shape_type, t, 2.0f); // too small

    assert(shape_id == -1); // ignored
}


void test_hit_negative_t() {
    View v;

    v.add_sphere(std::make_unique<Sphere>(
        Point3D{0,0,-5}, 1.0f, Color(1,0,0) // behind camera
    ));

    Ray ray({0,0,0}, {0,0,1});

    Color color(0,0,0);
    int shape_id = -1;
    ShapeType shape_type = ShapeType::NONE;
    float t = MAX_DIST;

    std::vector<Sphere> spheres = v.get_spheres();
    std::vector<Plane> planes = v.get_planes();

    hit_shapes(ray, spheres.data(), spheres.size(), planes.data(), planes.size(), color, shape_id, shape_type, t, MAX_DIST);

    assert(shape_id == -1);
}
