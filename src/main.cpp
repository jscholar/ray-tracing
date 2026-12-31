#include "io/ppm.h"
#include "physics/ray_tracer.h"
#include "objects/sphere.h"
#include "objects/hit_list.h"
#include "objects/material.h"
#include "objects/sphere.h"
#include "camera.h"
#include "config/image_spec.h"
#include "scene/example_scene.h"

#include <fstream>
#include <string>
#include <vector>
#include <memory>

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
