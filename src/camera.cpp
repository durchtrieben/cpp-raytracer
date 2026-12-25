#include "rt/camera.hpp"

#include <cmath>
#include <numbers>

namespace rt {

Camera::Camera(const CameraSettings& settings, int image_width, int image_height)
    : origin_(settings.look_from)
{
    const double half_fov = settings.vertical_fov_deg * std::numbers::pi / 360.0;
    const double view_height = 2.0 * std::tan(half_fov) * settings.focus_distance;
    const double view_width = view_height * image_width / image_height;

    // Orthonormal basis: u right, v up, w backwards.
    const Vec3 w = normalized(settings.look_from - settings.look_at);
    const Vec3 u = normalized(cross(settings.up, w));
    const Vec3 v = cross(w, u);

    pixel_dx_ = (view_width / image_width) * u;
    pixel_dy_ = (-view_height / image_height) * v;
    top_left_ = origin_ - settings.focus_distance * w - 0.5 * view_width * u
              + 0.5 * view_height * v;

    lens_u_ = (settings.aperture / 2.0) * u;
    lens_v_ = (settings.aperture / 2.0) * v;
}

Ray Camera::ray(double x, double y, Rng& rng) const
{
    const Vec3 lens = random_in_unit_disk(rng);
    const Vec3 from = origin_ + lens.x * lens_u_ + lens.y * lens_v_;
    const Vec3 target = top_left_ + x * pixel_dx_ + y * pixel_dy_;
    return {from, target - from};
}

} // namespace rt
