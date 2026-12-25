#pragma once

#include "rt/rng.hpp"
#include "rt/vec3.hpp"

namespace rt {

struct CameraSettings {
    Vec3 look_from{0.0, 0.0, 0.0};
    Vec3 look_at{0.0, 0.0, -1.0};
    Vec3 up{0.0, 1.0, 0.0};
    double vertical_fov_deg = 90.0;
    double aperture = 0.0; // lens diameter, 0 gives a pinhole camera
    double focus_distance = 1.0;
};

// Thin lens camera for a given image size.
class Camera {
public:
    Camera(const CameraSettings& settings, int image_width, int image_height);

    // (x, y) are continuous pixel coordinates with (0, 0) at the top left corner
    // of the image, so the centre of the first pixel is (0.5, 0.5).
    Ray ray(double x, double y, Rng& rng) const;

private:
    Vec3 origin_;
    Vec3 top_left_; // on the focus plane
    Vec3 pixel_dx_;
    Vec3 pixel_dy_;
    Vec3 lens_u_;
    Vec3 lens_v_;
};

} // namespace rt
