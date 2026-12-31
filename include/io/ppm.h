#pragma once

#include <iostream>
#include <vector>

#include "physics/vec3.h"
#include "config/image_spec.h"

void write_ppm(std::ostream& out, const std::vector<color>& pixel_colors, const ImageSpec& image);