#include "io/ppm.h"
#include "rendering/ray_tracer.h"
#include "scene/hit_list.h"
#include "rendering/camera.h"
#include "rendering/image_spec.h"
#include "rendering/render_settings.h"
#include "math/vec3.h"
#include "scenes/example_scene.h"

#include <fstream>
#include <string>
#include <vector>
#include <iostream>

std::string file_name { "example-image.ppm" };

int main() {
	// Image
	ImageSpec image = image_specs::_1080();

	// Render Settings
	RenderSettings render_settings = {
		.num_samples = 10,
		.max_bounces = 5
	};

	// Scene
	const hit_list& example_scene = create_example_scene();

	// Camera
	camera cam1(point3(0, 0, 0), 75, image.aspect_ratio);

	// Render pixels
	const std::vector<color>& pixel_colors = ray_tracer::render(cam1, example_scene, image, render_settings);

	// Write Image
	std::ofstream image_file;
	image_file.open(file_name);
	write_ppm(image_file, pixel_colors, image);

	std::cerr << "\nDone.\n";
}
