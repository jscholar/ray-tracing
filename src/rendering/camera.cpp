#include "rendering/camera.h"
#include "math/math_utils.h"

camera::camera() {};
camera::camera(const point3& origin, const double vertical_fov_deg, const double aspect_ratio) {
    auto theta = math_utils::degrees_to_radians(vertical_fov_deg);
    auto h = std::tan(theta / 2);
    auto viewport_height = 2.0 * h;
    auto viewport_width = aspect_ratio * viewport_height;

    auto focal_length = 1.0;

    origin_ = origin;
    horizontal_ = vec3(viewport_width, 0.0, 0.0);
    vertical_ = vec3(0.0, viewport_height, 0.0);
    lower_left_corner_ = origin_ - horizontal_ / 2 - vertical_ / 2 - vec3(0, 0, focal_length);
}

ray camera::get_ray(double u, double v) const {
    return ray(origin_, lower_left_corner_ + u * horizontal_ + v * vertical_ - origin_);
}