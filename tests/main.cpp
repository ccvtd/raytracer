#include <iostream>

void test_sphere_hit();
void test_sphere_miss();
void test_plane_hit();
void test_plane_parallel();

void test_hit_single_sphere();
void test_hit_miss();
void test_hit_closest_sphere();
void test_hit_sphere_vs_plane();
void test_hit_depth_limit();
void test_hit_negative_t();

int main() {
    test_sphere_hit();
    test_sphere_miss();
    test_plane_hit();
    test_plane_parallel();

    test_hit_single_sphere();
    test_hit_miss();
    test_hit_closest_sphere();
    test_hit_sphere_vs_plane();
    test_hit_depth_limit();
    test_hit_negative_t();

    std::cout << "All tests passed\n";
    return 0;
}
