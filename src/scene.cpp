#include "rt/scene.hpp"

#include <cmath>

namespace rt {

std::optional<Hit> intersect(const Sphere& sphere, const Ray& ray, double t_min, double t_max)
{
    // |origin + t*dir - center|^2 = r^2, with b = -2h to drop the factors of 2
    const Vec3 to_center = sphere.center - ray.origin;
    const double a = dot(ray.direction, ray.direction);
    const double h = dot(ray.direction, to_center);
    const double c = dot(to_center, to_center) - sphere.radius * sphere.radius;
    const double discriminant = h * h - a * c;
    if (discriminant < 0.0) {
        return std::nullopt;
    }

    const double root = std::sqrt(discriminant);
    double t = (h - root) / a;
    if (t <= t_min || t >= t_max) {
        // near side is out of range, e.g. because we started inside
        t = (h + root) / a;
        if (t <= t_min || t >= t_max) {
            return std::nullopt;
        }
    }

    Hit hit;
    hit.t = t;
    hit.point = ray.at(t);
    const Vec3 outward = (hit.point - sphere.center) / sphere.radius;
    hit.front_face = dot(ray.direction, outward) < 0.0;
    hit.normal = hit.front_face ? outward : -outward;
    hit.material = &sphere.material;
    return hit;
}

std::optional<Hit> closest_hit(std::span<const Sphere> spheres, const Ray& ray, double t_min,
                               double t_max)
{
    std::optional<Hit> closest;
    for (const Sphere& sphere : spheres) {
        if (auto hit = intersect(sphere, ray, t_min, t_max)) {
            t_max = hit->t;
            closest = hit;
        }
    }
    return closest;
}

} // namespace rt
