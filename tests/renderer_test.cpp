#include <gtest/gtest.h>

#include <cmath>
#include <sstream>
#include <string>

#include "rt/renderer.hpp"
#include "test_util.hpp"

namespace {

rt::RenderSettings tiny_settings()
{
    rt::RenderSettings settings;
    settings.width = 32;
    settings.height = 18;
    settings.samples_per_pixel = 4;
    settings.max_depth = 8;
    settings.seed = 42;
    return settings;
}

std::string ppm_bytes(const rt::Scene& scene, const rt::RenderSettings& settings)
{
    std::ostringstream out;
    rt::write_ppm(out, rt::render(scene, settings));
    return out.str();
}

} // namespace

TEST(Render, SameBytesForAnyThreadCount)
{
    const rt::Scene scene = rt::small_scene();
    auto settings = tiny_settings();
    settings.threads = 1;
    const std::string reference = ppm_bytes(scene, settings);

    for (int threads : {2, 3, 8, 64}) { // 64 is more than there are rows
        settings.threads = threads;
        EXPECT_EQ(ppm_bytes(scene, settings), reference) << threads << " threads";
    }
}

TEST(Render, SeedChangesTheNoise)
{
    const rt::Scene scene = rt::small_scene();
    auto settings = tiny_settings();
    const std::string first = ppm_bytes(scene, settings);
    settings.seed = 43;
    EXPECT_NE(ppm_bytes(scene, settings), first);
}

TEST(Render, AllPixelsAreFinite)
{
    for (const rt::Scene& scene : {rt::small_scene(), rt::sphere_field()}) {
        const rt::Image image = rt::render(scene, tiny_settings());
        for (const rt::Color& c : image.pixels()) {
            ASSERT_TRUE(std::isfinite(c.x) && std::isfinite(c.y) && std::isfinite(c.z));
        }
    }
}

TEST(Trace, MissReturnsTheSkyGradient)
{
    const rt::Scene empty;
    rt::Rng rng(1);
    expect_near(rt::trace(empty, {{}, {0, 3, 0}}, 1, rng), {0.5, 0.7, 1.0});
    expect_near(rt::trace(empty, {{}, {0, -3, 0}}, 1, rng), {1.0, 1.0, 1.0});
}

TEST(Trace, IsBlackWhenTheDepthBudgetRunsOut)
{
    rt::Scene mirror;
    mirror.spheres = {{{0, 0, -3}, 1.0, rt::Metal{{0.5, 0.5, 0.5}, 0.0}}};
    const rt::Ray head_on{{}, {0, 0, -1}};
    rt::Rng rng(1);

    expect_near(rt::trace(mirror, head_on, 1, rng), {0, 0, 0});
    // one bounce straight back to the horizon, attenuated by the albedo
    expect_near(rt::trace(mirror, head_on, 2, rng), {0.375, 0.425, 0.5});
}
