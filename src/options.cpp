#include "rt/options.hpp"

#include <algorithm>
#include <charconv>
#include <cstdint>
#include <stdexcept>

namespace rt {
namespace {

template <typename T>
T parse_number(std::string_view flag, std::string_view text, T lo, T hi)
{
    T value{};
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || end != text.data() + text.size() || value < lo || value > hi) {
        throw std::invalid_argument(std::string(flag) + ": expected an integer from "
                                    + std::to_string(lo) + " to " + std::to_string(hi) + ", got '"
                                    + std::string(text) + "'");
    }
    return value;
}

} // namespace

const std::string_view usage_text =
    "usage: raytracer [options]\n"
    "  -o, --output PATH   output file, binary PPM (default render.ppm)\n"
    "      --scene NAME    small or spheres (default spheres)\n"
    "      --width N       image width, height is 9/16 of it (default 400)\n"
    "      --samples N     samples per pixel (default 50)\n"
    "      --depth N       maximum ray segments per sample (default 20)\n"
    "      --threads N     render threads, 0 = all cores (default 0)\n"
    "      --seed N        random seed (default 1)\n"
    "  -h, --help          show this text\n";

Options parse_options(std::span<const char* const> args)
{
    Options options;
    RenderSettings& render = options.render;

    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string_view flag = args[i];
        if (flag == "-h" || flag == "--help") {
            options.help = true;
            continue;
        }

        auto value = [&]() -> std::string_view {
            if (i + 1 >= args.size()) {
                throw std::invalid_argument(std::string(flag) + " needs a value");
            }
            return args[++i];
        };

        if (flag == "-o" || flag == "--output") {
            options.output = value();
        } else if (flag == "--scene") {
            const std::string_view name = value();
            if (name == "small") {
                options.scene = SceneId::small;
            } else if (name == "spheres") {
                options.scene = SceneId::spheres;
            } else {
                throw std::invalid_argument("unknown scene '" + std::string(name) + "'");
            }
        } else if (flag == "--width") {
            render.width = parse_number(flag, value(), 1, 16384);
        } else if (flag == "--samples") {
            render.samples_per_pixel = parse_number(flag, value(), 1, 1'000'000);
        } else if (flag == "--depth") {
            render.max_depth = parse_number(flag, value(), 1, 1000);
        } else if (flag == "--threads") {
            render.threads = parse_number(flag, value(), 0, 1024);
        } else if (flag == "--seed") {
            render.seed = parse_number<std::uint64_t>(flag, value(), 0, UINT64_MAX);
        } else {
            throw std::invalid_argument("unknown option '" + std::string(flag) + "'");
        }
    }

    render.height = std::max(1, render.width * 9 / 16);
    return options;
}

} // namespace rt
