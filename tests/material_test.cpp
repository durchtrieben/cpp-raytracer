#include <gtest/gtest.h>

#include <cmath>

#include "rt/material.hpp"
#include "test_util.hpp"

using rt::Vec3;

namespace {

// Surface in the xz plane, hit at the origin from above.
rt::Hit floor_hit(bool front_face = true)
{
    rt::Hit hit;
    hit.normal = {0, 1, 0};
    hit.front_face = front_face;
    return hit;
}

} // namespace

TEST(Lambertian, ScattersIntoTheUpperHemisphere)
{
    const rt::Material material = rt::Lambertian{{0.1, 0.2, 0.3}};
    rt::Rng rng(7);
    for (int i = 0; i < 1000; ++i) {
        const auto s = rt::scatter(material, {{0, 1, 0}, {0, -1, 0}}, floor_hit(), rng);
        ASSERT_TRUE(s.has_value());
        EXPECT_GE(s->ray.direction.y, 0.0);
        EXPECT_GT(rt::length(s->ray.direction), 0.0);
        expect_near(s->attenuation, {0.1, 0.2, 0.3});
    }
}

TEST(Metal, WithoutFuzzIsAMirror)
{
    rt::Rng rng(7);
    const auto s = rt::scatter(rt::Metal{{0.5, 0.5, 0.5}, 0.0}, {{-1, 1, 0}, {1, -1, 0}},
                               floor_hit(), rng);
    ASSERT_TRUE(s.has_value());
    expect_near(s->ray.direction, rt::normalized({1, 1, 0}));
}

TEST(Metal, FuzzAbsorbsSomeGrazingRays)
{
    const rt::Material material = rt::Metal{{1, 1, 1}, 1.0};
    rt::Rng rng(7);
    int absorbed = 0;
    for (int i = 0; i < 1000; ++i) {
        const auto s = rt::scatter(material, {{-1, 0.01, 0}, {1, -0.01, 0}}, floor_hit(), rng);
        if (s) {
            EXPECT_GT(s->ray.direction.y, 0.0);
        } else {
            ++absorbed;
        }
    }
    EXPECT_GT(absorbed, 300);
    EXPECT_LT(absorbed, 700);
}

TEST(Dielectric, SchlickReflectanceAtNormalIncidence)
{
    // head on, glass reflects ((1.5 - 1) / (1.5 + 1))^2 = 4% and passes the rest
    const rt::Material glass = rt::Dielectric{1.5};
    rt::Rng rng(7);
    constexpr int trials = 20000;
    int reflected = 0;
    for (int i = 0; i < trials; ++i) {
        const auto s = rt::scatter(glass, {{0, 1, 0}, {0, -1, 0}}, floor_hit(), rng);
        ASSERT_TRUE(s.has_value());
        expect_near(s->attenuation, {1, 1, 1});
        EXPECT_NEAR(std::abs(s->ray.direction.y), 1.0, 1e-12);
        if (s->ray.direction.y > 0) {
            ++reflected;
        }
    }
    EXPECT_NEAR(static_cast<double>(reflected) / trials, 0.04, 0.008);
}

TEST(Dielectric, AlwaysReflectsUnderTotalInternalReflection)
{
    const rt::Material glass = rt::Dielectric{1.5};
    const Vec3 grazing = rt::normalized({1, -0.3, 0});
    rt::Rng rng(7);
    for (int i = 0; i < 200; ++i) {
        const auto s = rt::scatter(glass, {{}, grazing}, floor_hit(false), rng);
        ASSERT_TRUE(s.has_value());
        expect_near(s->ray.direction, {grazing.x, -grazing.y, grazing.z});
    }
}

TEST(Dielectric, IndexOneDoesNotBendRays)
{
    const Vec3 in = rt::normalized({1, -1, 0});
    rt::Rng rng(7);
    const auto s = rt::scatter(rt::Dielectric{1.0}, {{}, in}, floor_hit(), rng);
    ASSERT_TRUE(s.has_value());
    expect_near(s->ray.direction, in);
}
