#include "rt/material.hpp"

#include <algorithm>
#include <cmath>

namespace rt {
namespace {

// Schlick's approximation of the Fresnel reflectance.
double reflectance(double cosine, double eta)
{
    double r0 = (1.0 - eta) / (1.0 + eta);
    r0 *= r0;
    return r0 + (1.0 - r0) * std::pow(1.0 - cosine, 5);
}

struct ScatterVisitor {
    const Ray& incoming;
    const Hit& hit;
    Rng& rng;

    std::optional<Scatter> operator()(const Lambertian& m) const
    {
        Vec3 direction = hit.normal + random_unit_vector(rng);
        // The two can cancel almost exactly, which would give NaNs later on.
        if (dot(direction, direction) < 1e-12) {
            direction = hit.normal;
        }
        return Scatter{{hit.point, direction}, m.albedo};
    }

    std::optional<Scatter> operator()(const Metal& m) const
    {
        const Vec3 mirrored = reflect(normalized(incoming.direction), hit.normal);
        const Vec3 direction = mirrored + m.fuzz * random_unit_vector(rng);
        // Fuzz can push the ray below the surface; treat that as absorbed.
        if (dot(direction, hit.normal) <= 0.0) {
            return std::nullopt;
        }
        return Scatter{{hit.point, direction}, m.albedo};
    }

    std::optional<Scatter> operator()(const Dielectric& m) const
    {
        const double eta = hit.front_face ? 1.0 / m.refraction_index : m.refraction_index;
        const Vec3 unit = normalized(incoming.direction);
        const double cos_in = std::min(-dot(unit, hit.normal), 1.0);

        auto direction = refract(unit, hit.normal, eta);
        if (!direction || rng.uniform() < reflectance(cos_in, eta)) {
            direction = reflect(unit, hit.normal);
        }
        return Scatter{{hit.point, *direction}, {1.0, 1.0, 1.0}};
    }
};

} // namespace

std::optional<Scatter> scatter(const Material& material, const Ray& incoming, const Hit& hit,
                               Rng& rng)
{
    return std::visit(ScatterVisitor{incoming, hit, rng}, material);
}

} // namespace rt
