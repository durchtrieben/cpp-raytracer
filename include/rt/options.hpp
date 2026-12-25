#pragma once

#include <span>
#include <string>
#include <string_view>

#include "rt/renderer.hpp"

namespace rt {

enum class SceneId { small, spheres };

struct Options {
    std::string output = "render.ppm";
    SceneId scene = SceneId::spheres;
    RenderSettings render;
    bool help = false;
};

extern const std::string_view usage_text;

// Takes the arguments without the program name. Throws std::invalid_argument
// with a message meant for the user. Image height follows from the width (16:9).
Options parse_options(std::span<const char* const> args);

} // namespace rt
