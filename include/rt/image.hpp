#pragma once

#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <vector>

#include "rt/vec3.hpp"

namespace rt {

// Row-major framebuffer in linear color, top row first.
class Image {
public:
    Image(int width, int height)
        : width_(width), height_(height),
          pixels_(static_cast<std::size_t>(width) * static_cast<std::size_t>(height))
    {
    }

    int width() const { return width_; }
    int height() const { return height_; }

    Color& at(int x, int y) { return pixels_[index(x, y)]; }
    const Color& at(int x, int y) const { return pixels_[index(x, y)]; }

    const std::vector<Color>& pixels() const { return pixels_; }

private:
    std::size_t index(int x, int y) const
    {
        return static_cast<std::size_t>(y) * static_cast<std::size_t>(width_)
             + static_cast<std::size_t>(x);
    }

    int width_;
    int height_;
    std::vector<Color> pixels_;
};

// Gamma corrects (2.2) and quantizes one linear channel.
std::uint8_t to_byte(double linear);

// Binary PPM (P6). The stream must be opened in binary mode.
void write_ppm(std::ostream& out, const Image& image);

} // namespace rt
