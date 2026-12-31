#pragma once

struct ImageSpec {
 	int width;
 	int height;

    double aspect_ratio;
};

namespace image_specs {
    ImageSpec _1080();
}