#pragma once

#include <optional>
#include <span>
#include <vector>

#include "rt/camera.hpp"
#include "rt/material.hpp"
#include "rt/vec3.hpp"

namespace rt {

struct Sphere {
    Vec3 center;
    double radius = 1.0;
    Material material;
};

struct Scene {
    std::vector<Sphere> spheres;
    CameraSettings camera;
};

// Nearest intersection with t strictly inside (t_min, t_max). The returned hit
// points into the sphere, so it must not outlive it.
std::optional<Hit> intersect(const Sphere& sphere, const Ray& ray, double t_min, double t_max);
std::optional<Hit> closest_hit(std::span<const Sphere> spheres, const Ray& ray, double t_min,
                               double t_max);

// Three spheres, one of each material.
Scene small_scene();

// A ground plane (really a huge sphere) covered in several hundred small ones.
// The layout is fixed, independent of the render seed.
Scene sphere_field();

} // namespace rt
