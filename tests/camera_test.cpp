#include <gtest/gtest.h>

#include "rt/camera.hpp"
#include "test_util.hpp"

TEST(Camera, PinholeRaysCoverTheFieldOfView)
{
    // defaults: at the origin looking down -z, 90 degrees vertically
    const rt::Camera camera({}, 200, 100);
    rt::Rng rng(1);

    const rt::Ray centre = camera.ray(100, 50, rng);
    expect_near(centre.origin, {0, 0, 0});
    expect_near(centre.direction, {0, 0, -1});

    expect_near(camera.ray(0, 0, rng).direction, {-2, 1, -1});
    expect_near(camera.ray(200, 100, rng).direction, {2, -1, -1});
}

TEST(Camera, LensRaysConvergeOnTheFocusPlane)
{
    rt::CameraSettings settings;
    settings.aperture = 0.5;
    settings.focus_distance = 4.0;
    const rt::Camera camera(settings, 100, 100);
    rt::Rng rng(1);

    const rt::Ray first = camera.ray(20, 30, rng);
    const rt::Ray second = camera.ray(20, 30, rng);
    EXPECT_GT(rt::length(first.origin - second.origin), 0.0);
    EXPECT_LE(rt::length(first.origin), 0.25);

    // direction reaches the focus plane at t = 1
    expect_near(first.at(1.0), second.at(1.0));
    EXPECT_NEAR(first.at(1.0).z, -4.0, 1e-12);
}
