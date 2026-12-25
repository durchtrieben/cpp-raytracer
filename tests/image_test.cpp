#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "rt/image.hpp"

TEST(ToByte, ClampsAndGammaCorrects)
{
    EXPECT_EQ(rt::to_byte(0.0), 0);
    EXPECT_EQ(rt::to_byte(1.0), 255);
    EXPECT_EQ(rt::to_byte(-0.5), 0);
    EXPECT_EQ(rt::to_byte(7.0), 255);
    EXPECT_EQ(rt::to_byte(0.5), 186); // 0.5^(1/2.2) * 255 = 186.1
}

TEST(WritePpm, HeaderThenRowsFromTheTop)
{
    rt::Image image(2, 2);
    image.at(0, 0) = {1, 0, 0};
    image.at(1, 0) = {0, 1, 0};
    image.at(0, 1) = {0, 0, 1};
    image.at(1, 1) = {1, 1, 1};

    std::ostringstream out;
    rt::write_ppm(out, image);

    const std::string pixels{"\xff\x00\x00" "\x00\xff\x00" "\x00\x00\xff" "\xff\xff\xff", 12};
    EXPECT_EQ(out.str(), "P6\n2 2\n255\n" + pixels);
}
