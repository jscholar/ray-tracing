#pragma once

#include <iostream>
#include <vector>

#include "math/vec3.h"
#include "rendering/image_spec.h"

void write_ppm(std::ostream& out, const std::vector<color>& pixel_colors, const ImageSpec& image);