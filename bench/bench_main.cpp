#include <benchmark/benchmark.h>

#include <limits>
#include <vector>

#include "rt/renderer.hpp"

namespace {

constexpr double inf = std::numeric_limits<double>::infinity();

void intersect_sphere(benchmark::State& state, double aim_y)
{
    const rt::Sphere sphere{{0.0, 0.0, -3.0}, 1.0, rt::Lambertian{}};
    rt::Ray ray{{0.0, 0.0, 0.0}, {0.0, aim_y, -1.0}};
    for (auto _ : state) {
        benchmark::DoNotOptimize(ray);
        benchmark::DoNotOptimize(rt::intersect(sphere, ray, 1e-3, inf));
    }
}
BENCHMARK_CAPTURE(intersect_sphere, hit, 0.1);
BENCHMARK_CAPTURE(intersect_sphere, miss, 1.0);

// Linear search over the whole field, which is where a render spends its time.
void closest_hit_sphere_field(benchmark::State& state)
{
    const rt::Scene scene = rt::sphere_field();
    const rt::Camera camera(scene.camera, 64, 36);
    rt::Rng rng(1);
    std::vector<rt::Ray> rays;
    for (int y = 0; y < 36; ++y) {
        for (int x = 0; x < 64; ++x) {
            rays.push_back(camera.ray(x + 0.5, y + 0.5, rng));
        }
    }

    std::size_t i = 0;
    for (auto _ : state) {
        benchmark::DoNotOptimize(rt::closest_hit(scene.spheres, rays[i], 1e-3, inf));
        i = (i + 1) % rays.size();
    }
    state.SetItemsProcessed(state.iterations()
                            * static_cast<benchmark::IterationCount>(scene.spheres.size()));
}
BENCHMARK(closest_hit_sphere_field);

void render_sphere_field(benchmark::State& state)
{
    const rt::Scene scene = rt::sphere_field();
    rt::RenderSettings settings;
    settings.width = 96;
    settings.height = 54;
    settings.samples_per_pixel = 4;
    settings.max_depth = 10;
    settings.threads = static_cast<int>(state.range(0));
    for (auto _ : state) {
        const rt::Image image = rt::render(scene, settings);
        benchmark::DoNotOptimize(image.pixels().data());
    }
}
BENCHMARK(render_sphere_field)
    ->ArgName("threads")
    ->RangeMultiplier(2)
    ->Range(1, 16)
    ->Unit(benchmark::kMillisecond)
    ->UseRealTime();

} // namespace
