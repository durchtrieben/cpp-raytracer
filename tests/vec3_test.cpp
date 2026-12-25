#include <gtest/gtest.h>

#include <cmath>

#include "rt/vec3.hpp"
#include "test_util.hpp"

using rt::Vec3;

TEST(Vec3, CrossIsRightHanded)
{
    expect_near(rt::cross({1, 0, 0}, {0, 1, 0}), {0, 0, 1});
    expect_near(rt::cross({0, 1, 0}, {1, 0, 0}), {0, 0, -1});
}

TEST(Vec3, DotAndLength)
{
    EXPECT_DOUBLE_EQ(rt::dot({1, 2, 3}, {4, -5, 6}), 12.0);
    EXPECT_DOUBLE_EQ(rt::length({2, 3, 6}), 7.0);
    EXPECT_DOUBLE_EQ(rt::length(rt::normalized({3, -4, 12})), 1.0);
}

TEST(Vec3, ReflectFlipsTheNormalComponent)
{
    expect_near(rt::reflect({1, -1, 0}, {0, 1, 0}), {1, 1, 0});
}

TEST(Vec3, RefractFollowsSnellsLaw)
{
    const Vec3 in = rt::normalized({1, -1, 0});
    const Vec3 normal{0, 1, 0};
    const double eta = 1.0 / 1.5;

    const auto out = rt::refract(in, normal, eta);
    ASSERT_TRUE(out.has_value());
    EXPECT_NEAR(rt::length(*out), 1.0, 1e-12);
    // tangential part is sin(angle), since both are unit vectors
    EXPECT_NEAR(out->x, eta * in.x, 1e-12);
    EXPECT_LT(out->y, 0.0);
}

TEST(Vec3, RefractStraightThroughAtNormalIncidence)
{
    const auto out = rt::refract({0, -1, 0}, {0, 1, 0}, 1.5);
    ASSERT_TRUE(out.has_value());
    expect_near(*out, {0, -1, 0});
}

TEST(Vec3, TotalInternalReflectionPastTheCriticalAngle)
{
    // glass to air: critical angle is asin(1/1.5), about 41.8 degrees
    const Vec3 normal{0, 1, 0};
    const auto below = Vec3{std::sin(0.70), -std::cos(0.70), 0};
    const auto above = Vec3{std::sin(0.76), -std::cos(0.76), 0};

    EXPECT_TRUE(rt::refract(below, normal, 1.5).has_value());
    EXPECT_FALSE(rt::refract(above, normal, 1.5).has_value());
}
