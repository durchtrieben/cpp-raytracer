#pragma once

#include <optional>
#include <variant>

#include "rt/rng.hpp"
#include "rt/vec3.hpp"

namespace rt {

struct Lambertian {
    Color albedo;
};

struct Metal {
    Color albedo;
    double fuzz = 0.0; // 0 is a perfect mirror, 1 is very rough
};

struct Dielectric {
    // Relative to the surrounding medium. Below 1 models a bubble, e.g. 1/1.5
    // for air inside glass.
    double refraction_index = 1.5;
};

using Material = std::variant<Lambertian, Metal, Dielectric>;

struct Hit {
    double t = 0.0;
    Vec3 point;
    Vec3 normal;     // unit length, always facing against the incoming ray
    bool front_face = true;
    const Material* material = nullptr;
};

struct Scatter {
    Ray ray;
    Color attenuation;
};

// Empty if the ray is absorbed.
std::optional<Scatter> scatter(const Material& material, const Ray& incoming, const Hit& hit,
                               Rng& rng);

} // namespace rt
