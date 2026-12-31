#pragma once

#include "physics/vec3.h"
#include "physics/ray.h"

class camera {
private:
    point3 origin_;
    point3 lower_left_corner_;
    vec3 horizontal_;
    vec3 vertical_;
public:
    camera();

    // point camera
    camera(const point3& origin, const double vertical_fov_deg, const double aspect_ratio);

    ray get_ray(double s, double t) const;
};
