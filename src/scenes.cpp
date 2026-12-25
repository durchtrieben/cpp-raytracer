#include "rt/scene.hpp"

namespace rt {

Scene small_scene()
{
    Scene scene;
    scene.spheres = {
        {{0.0, -100.5, -1.0}, 100.0, Lambertian{{0.8, 0.8, 0.0}}},
        {{0.0, 0.0, -1.2}, 0.5, Lambertian{{0.1, 0.2, 0.5}}},
        {{-1.0, 0.0, -1.0}, 0.5, Dielectric{1.5}},
        {{-1.0, 0.0, -1.0}, 0.4, Dielectric{1.0 / 1.5}}, // makes the glass ball hollow
        {{1.0, 0.0, -1.0}, 0.5, Metal{{0.8, 0.6, 0.2}, 0.3}},
    };

    scene.camera.look_from = {-2.0, 2.0, 1.0};
    scene.camera.look_at = {0.0, 0.0, -1.0};
    scene.camera.vertical_fov_deg = 30.0;
    scene.camera.aperture = 0.1;
    scene.camera.focus_distance = length(scene.camera.look_from - scene.camera.look_at);
    return scene;
}

Scene sphere_field()
{
    Scene scene;
    scene.spheres.push_back({{0.0, -1000.0, 0.0}, 1000.0, Lambertian{{0.5, 0.5, 0.5}}});

    Rng rng(2024);
    auto random_color = [&rng](double lo, double hi) {
        return Color{rng.uniform(lo, hi), rng.uniform(lo, hi), rng.uniform(lo, hi)};
    };

    const Sphere big[] = {
        {{0.0, 1.0, 0.0}, 1.0, Dielectric{1.5}},
        {{-4.0, 1.0, 0.0}, 1.0, Lambertian{{0.4, 0.2, 0.1}}},
        {{4.0, 1.0, 0.0}, 1.0, Metal{{0.7, 0.6, 0.5}, 0.0}},
    };

    // One small sphere per grid cell, jittered so it doesn't look like a grid.
    constexpr double radius = 0.2;
    for (int i = -11; i < 11; ++i) {
        for (int j = -11; j < 11; ++j) {
            const Vec3 center{i + 0.9 * rng.uniform(), radius, j + 0.9 * rng.uniform()};

            bool overlaps = false;
            for (const Sphere& other : big) {
                const Vec3 offset{center.x - other.center.x, 0.0, center.z - other.center.z};
                overlaps = overlaps || length(offset) < other.radius + radius;
            }
            if (overlaps) {
                continue;
            }

            Material material;
            const double pick = rng.uniform();
            if (pick < 0.8) {
                material = Lambertian{random_color(0.0, 1.0) * random_color(0.0, 1.0)};
            } else if (pick < 0.95) {
                const Color albedo = random_color(0.5, 1.0);
                material = Metal{albedo, rng.uniform(0.0, 0.5)};
            } else {
                material = Dielectric{1.5};
            }
            scene.spheres.push_back({center, radius, material});
        }
    }
    scene.spheres.insert(scene.spheres.end(), std::begin(big), std::end(big));

    scene.camera.look_from = {13.0, 2.0, 3.0};
    scene.camera.look_at = {0.0, 0.0, 0.0};
    scene.camera.vertical_fov_deg = 20.0;
    scene.camera.aperture = 0.1;
    scene.camera.focus_distance = 10.0;
    return scene;
}

} // namespace rt
