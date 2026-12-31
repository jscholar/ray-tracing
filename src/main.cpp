#include "io/color.h"
#include "physics/vec3.h"
#include "physics/ray.h"
#include "physics/scattering.h"
#include "physics/math_utils.h"
#include "physics/ray_tracer.h"
#include "objects/hittable.h"
#include "objects/sphere.h"
#include "objects/hit_list.h"
#include "objects/material.h"
#include "objects/sphere.h"
#include "camera.h"
#include "config/image_spec.h"

#include <fstream>
#include <string>
#include <vector>
#include <optional>
#include <memory>

std::string file_name { "example-image.ppm" };

int main() {

	std::ofstream image_file;
	image_file.open(file_name);

	// Image
	ImageSpec image = image_specs::_1080();

	// Render Settings
	auto num_samples = 10;

	// Camera
	camera cam1(point3(0, 0, 0), 60, image.aspect_ratio);

	// Materials
	auto mat_stone = std::make_shared<stone>();
	auto mat_grass = std::make_shared<grass>();
	auto mat_ocean = std::make_shared<ocean>();
	auto mat_fluorescent = std::make_shared<fluorescent_white>();
	auto mat_gold = std::make_shared<gold>();
	auto mat_metal = std::make_shared<metal>();

	// Scene
	std::shared_ptr<sphere> sphere2 = std::make_shared<sphere>(sphere(point3(0, 1, -8.5), 1.5, color(0.0, 1.0, 0.0), mat_gold));
	std::shared_ptr<sphere> sphere3 = std::make_shared<sphere>(sphere(point3(-2.5, 0.5, -10), 1.0, color(0.0, 1.0, 0.0), mat_metal));
	std::shared_ptr<sphere> sphere5 = std::make_shared<sphere>(sphere(point3(0.25, -0.25, -6.5), 0.25, color(0.0, 1.0, 0.0), mat_metal));

	std::shared_ptr<sphere> hill1 = std::make_shared<sphere>(sphere(point3(3.5, -1.25, -4.5), 1.3, color(0.0, 1.0, 0.0), mat_grass));

	std::shared_ptr<sphere> mountain1 = std::make_shared<sphere>(sphere(point3(-25, -15, -30), 30, color(0.0, 1.0, 0.0), mat_stone));

	std::shared_ptr<sphere> moon = std::make_shared<sphere>(sphere(point3(25, 15, -75), 15.0, color(0.0, 1.0, 0.0), mat_fluorescent));
	std::shared_ptr<sphere> moon2 = std::make_shared<sphere>(sphere(point3(55, 23, -75), 5.0, color(0.0, 1.0, 0.0), mat_metal));
	std::shared_ptr<sphere> earth = std::make_shared<sphere>(sphere(point3(0, -200.5, -1), 200.0, color(0.0, 1.0, 0.0), mat_ocean));

	std::vector<std::shared_ptr<hittable>> sphere_vec = { sphere2, sphere3, sphere5, hill1, mountain1, earth, moon, moon2 };
	hit_list spheres = hit_list(sphere_vec);

	// Render pixels
	std::vector<color> pixel_colors(image.width * image.height);
	int pixel_index = 0;
	for (int j = image.height - 1; j >= 0; --j) {
		for (int i = 0; i < image.width; ++i) {

			color stacked_color = color(0, 0, 0);
			for (int sample_number = 0; sample_number < num_samples; ++sample_number) {
				auto u = (i + math_utils::random_double()) / (image.width - 1);
				auto v = (j + math_utils::random_double()) / (image.height - 1);

				color pixel_color = ray_tracer::ray_color(cam1.get_ray(u, v), spheres, 0);

				stacked_color += pixel_color;
			}

			stacked_color /= num_samples;
			pixel_colors[pixel_index++] = stacked_color;
		}
	}

	// Write Image
	image_file << "P3\n" << image.width << " " << image.height << "\n255\n";
	for (const auto& pixel_color : pixel_colors) {
		write_color(image_file, pixel_color);
	}

	std::cerr << "\nDone.\n";
}
