#include "io/ppm.h"
#include "io/color.h"

#include <iostream>
#include <vector>

void write_ppm(std::ostream& out, const std::vector<color>& pixel_colors, const ImageSpec& image) {
    out << "P3\n" << image.width << " " << image.height << "\n255\n";
    for (const auto& pixel_color : pixel_colors) {
        write_color(out, pixel_color);
    }
}