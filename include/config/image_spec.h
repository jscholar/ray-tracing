#pragma once

struct ImageSpec {
 	int width;
 	int height;

    double aspect_ratio;

    ImageSpec(int w, int h) {
        width = w;
        height = h;
        aspect_ratio = static_cast<double>(w) / static_cast<double>(h);
    }
};

namespace image_specs {
    ImageSpec _1080();
}