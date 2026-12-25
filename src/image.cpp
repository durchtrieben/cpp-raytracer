#include "rt/image.hpp"

#include <algorithm>
#include <cmath>
#include <ostream>

namespace rt {

std::uint8_t to_byte(double linear)
{
    const double encoded = std::pow(std::clamp(linear, 0.0, 1.0), 1.0 / 2.2);
    return static_cast<std::uint8_t>(encoded * 255.0 + 0.5);
}

void write_ppm(std::ostream& out, const Image& image)
{
    out << "P6\n" << image.width() << ' ' << image.height() << "\n255\n";
    for (const Color& c : image.pixels()) {
        const char rgb[] = {static_cast<char>(to_byte(c.x)), static_cast<char>(to_byte(c.y)),
                            static_cast<char>(to_byte(c.z))};
        out.write(rgb, sizeof rgb);
    }
}

} // namespace rt
