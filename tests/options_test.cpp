#include <gtest/gtest.h>

#include <initializer_list>
#include <stdexcept>
#include <vector>

#include "rt/options.hpp"

namespace {

rt::Options parse(std::initializer_list<const char*> args)
{
    const std::vector<const char*> argv(args);
    return rt::parse_options(argv);
}

} // namespace

TEST(Options, ReadsAllFlags)
{
    const auto o = parse({"-o", "out.ppm", "--scene", "small", "--width", "640", "--samples", "9",
                          "--depth", "5", "--threads", "3", "--seed", "18446744073709551615"});
    EXPECT_EQ(o.output, "out.ppm");
    EXPECT_EQ(o.scene, rt::SceneId::small);
    EXPECT_EQ(o.render.width, 640);
    EXPECT_EQ(o.render.height, 360);
    EXPECT_EQ(o.render.samples_per_pixel, 9);
    EXPECT_EQ(o.render.max_depth, 5);
    EXPECT_EQ(o.render.threads, 3);
    EXPECT_EQ(o.render.seed, 18446744073709551615ULL);
}

TEST(Options, HeightNeverDropsToZero)
{
    EXPECT_EQ(parse({"--width", "1"}).render.height, 1);
}

TEST(Options, RejectsBadInput)
{
    EXPECT_THROW(parse({"--width"}), std::invalid_argument);
    EXPECT_THROW(parse({"--width", "0"}), std::invalid_argument);
    EXPECT_THROW(parse({"--width", "12px"}), std::invalid_argument);
    EXPECT_THROW(parse({"--samples", "-4"}), std::invalid_argument);
    EXPECT_THROW(parse({"--depth", "99999999999999999999"}), std::invalid_argument);
    EXPECT_THROW(parse({"--seed", ""}), std::invalid_argument);
    EXPECT_THROW(parse({"--scene", "cornell"}), std::invalid_argument);
    EXPECT_THROW(parse({"--fast"}), std::invalid_argument);
}
