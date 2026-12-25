#include "rt/renderer.hpp"

#include <algorithm>
#include <atomic>
#include <limits>
#include <thread>
#include <vector>

namespace rt {
namespace {

Color sky(const Vec3& direction)
{
    const double blend = 0.5 * (normalized(direction).y + 1.0);
    return (1.0 - blend) * Color{1.0, 1.0, 1.0} + blend * Color{0.5, 0.7, 1.0};
}

void render_row(const Scene& scene, const Camera& camera, const RenderSettings& settings, int y,
                Image& image)
{
    for (int x = 0; x < settings.width; ++x) {
        const auto pixel = static_cast<std::uint64_t>(y) * settings.width + x;
        Rng rng = Rng::for_stream(settings.seed, pixel);

        Color sum;
        for (int s = 0; s < settings.samples_per_pixel; ++s) {
            const double px = x + rng.uniform();
            const double py = y + rng.uniform();
            sum += trace(scene, camera.ray(px, py, rng), settings.max_depth, rng);
        }
        image.at(x, y) = sum / settings.samples_per_pixel;
    }
}

} // namespace

Color trace(const Scene& scene, Ray ray, int max_depth, Rng& rng)
{
    // Skips hits at t ~ 0 caused by rounding, which show up as shadow acne.
    constexpr double t_min = 1e-3;

    Color throughput{1.0, 1.0, 1.0};
    for (int depth = 0; depth < max_depth; ++depth) {
        const auto hit = closest_hit(scene.spheres, ray, t_min,
                                     std::numeric_limits<double>::infinity());
        if (!hit) {
            return throughput * sky(ray.direction);
        }

        const auto bounce = scatter(*hit->material, ray, *hit, rng);
        if (!bounce) {
            break;
        }
        throughput = throughput * bounce->attenuation;
        ray = bounce->ray;
    }
    return {};
}

Image render(const Scene& scene, const RenderSettings& settings)
{
    Image image(settings.width, settings.height);
    const Camera camera(scene.camera, settings.width, settings.height);

    int threads = settings.threads;
    if (threads <= 0) {
        threads = static_cast<int>(std::max(1u, std::thread::hardware_concurrency()));
    }
    threads = std::min(threads, settings.height);

    // Rows are handed out one at a time since their cost varies a lot (sky vs.
    // glass). Each row is written by exactly one thread.
    std::atomic<int> next_row{0};
    auto work = [&] {
        for (int y = next_row++; y < settings.height; y = next_row++) {
            render_row(scene, camera, settings, y, image);
        }
    };

    {
        std::vector<std::jthread> workers;
        workers.reserve(static_cast<std::size_t>(threads - 1));
        for (int i = 1; i < threads; ++i) {
            workers.emplace_back(work);
        }
        work(); // the calling thread does its share too
    } // joins

    return image;
}

} // namespace rt
