#include <gtest/gtest.h>

#include <limits>

#include "rt/scene.hpp"
#include "test_util.hpp"

namespace {

constexpr double inf = std::numeric_limits<double>::infinity();
const rt::Sphere unit_sphere{{0, 0, 0}, 1.0, rt::Lambertian{}};

} // namespace

TEST(SphereIntersect, FromOutside)
{
    const auto hit = rt::intersect(unit_sphere, {{0, 0, 5}, {0, 0, -2}}, 0.0, inf);
    ASSERT_TRUE(hit.has_value());
    EXPECT_DOUBLE_EQ(hit->t, 2.0); // in units of the direction length
    EXPECT_TRUE(hit->front_face);
    expect_near(hit->point, {0, 0, 1});
    expect_near(hit->normal, {0, 0, 1});
    EXPECT_EQ(hit->material, &unit_sphere.material);
}

TEST(SphereIntersect, FromInsideNormalPointsBackAtTheRay)
{
    const auto hit = rt::intersect(unit_sphere, {{0, 0, 0}, {0, 0, -1}}, 0.0, inf);
    ASSERT_TRUE(hit.has_value());
    EXPECT_DOUBLE_EQ(hit->t, 1.0);
    EXPECT_FALSE(hit->front_face);
    expect_near(hit->normal, {0, 0, 1});
}

TEST(SphereIntersect, TangentRayTouchesOnce)
{
    const auto hit = rt::intersect(unit_sphere, {{0, 1, 5}, {0, 0, -1}}, 0.0, inf);
    ASSERT_TRUE(hit.has_value());
    EXPECT_DOUBLE_EQ(hit->t, 5.0);
}

TEST(SphereIntersect, Misses)
{
    EXPECT_FALSE(rt::intersect(unit_sphere, {{0, 1.001, 5}, {0, 0, -1}}, 0.0, inf));
    // sphere is entirely behind the origin
    EXPECT_FALSE(rt::intersect(unit_sphere, {{0, 0, 5}, {0, 0, 1}}, 0.0, inf));
}

TEST(SphereIntersect, RespectsRange)
{
    // roots at t = 4 and t = 6
    const rt::Ray ray{{0, 0, 5}, {0, 0, -1}};

    EXPECT_FALSE(rt::intersect(unit_sphere, ray, 0.0, 3.9));
    EXPECT_FALSE(rt::intersect(unit_sphere, ray, 6.1, inf));
    EXPECT_FALSE(rt::intersect(unit_sphere, ray, 4.5, 5.5));
    // bounds are exclusive
    EXPECT_FALSE(rt::intersect(unit_sphere, ray, 0.0, 4.0));

    const auto far_side = rt::intersect(unit_sphere, ray, 4.0, inf);
    ASSERT_TRUE(far_side.has_value());
    EXPECT_DOUBLE_EQ(far_side->t, 6.0);
}

TEST(ClosestHit, PicksNearestRegardlessOfOrder)
{
    const rt::Sphere spheres[] = {
        {{0, 0, -10}, 1.0, rt::Lambertian{}},
        {{0, 0, -5}, 1.0, rt::Metal{}},
        {{0, 0, -20}, 1.0, rt::Dielectric{}},
    };
    const auto hit = rt::closest_hit(spheres, {{0, 0, 0}, {0, 0, -1}}, 0.0, inf);
    ASSERT_TRUE(hit.has_value());
    EXPECT_DOUBLE_EQ(hit->t, 4.0);
    EXPECT_EQ(hit->material, &spheres[1].material);
}
