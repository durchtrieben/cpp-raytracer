#pragma once

#include <cstdint>

#include "rt/image.hpp"
#include "rt/scene.hpp"

namespace rt {

struct RenderSettings {
    int width = 400;
    int height = 225;
    int samples_per_pixel = 50;
    int max_depth = 20; // ray segments per sample
    int threads = 0;    // 0 = one per hardware thread
    std::uint64_t seed = 1;
};

// Color seen along a ray after at most max_depth segments.
Color trace(const Scene& scene, Ray ray, int max_depth, Rng& rng);

// The result depends on the seed but not on the number of threads.
Image render(const Scene& scene, const RenderSettings& settings);

} // namespace rt
