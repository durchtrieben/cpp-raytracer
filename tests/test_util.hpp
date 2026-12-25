#pragma once

#include <gtest/gtest.h>

#include "rt/vec3.hpp"

inline void expect_near(const rt::Vec3& actual, const rt::Vec3& expected, double tolerance = 1e-12)
{
    EXPECT_NEAR(actual.x, expected.x, tolerance);
    EXPECT_NEAR(actual.y, expected.y, tolerance);
    EXPECT_NEAR(actual.z, expected.z, tolerance);
}
