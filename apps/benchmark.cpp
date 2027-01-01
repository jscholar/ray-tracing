#include "io/ppm.h"
#include "rendering/ray_tracer.h"
#include "scene/hit_list.h"
#include "rendering/camera.h"
#include "rendering/image_spec.h"
#include "rendering/render_settings.h"
#include "math/vec3.h"
#include "scenes/example_scene.h"
#include "io/json_conversions.h"

#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <chrono>
#include <nlohmann/json.hpp>

struct BenchmarkRecord {
	std::chrono::duration<double> elapsed_seconds;
	std::string build_config;
	RenderSettings render_settings;
	ImageSpec image_spec;

	void to_json(nlohmann::json& j) const {
		j = nlohmann::json{
			{"elapsed_seconds", elapsed_seconds.count()},
			{"build_config", build_config},
			{"render_settings", render_settings},
			{"image_spec", image_spec}
		};
	}
};

void record_benchmark(
	const std::chrono::duration<double>& elapsed_time,
	const RenderSettings& render_setting,
	const ImageSpec& image_spec
) {
	BenchmarkRecord record = {
		.elapsed_seconds = elapsed_time,
		.build_config = BUILD_CONFIG,
		.render_settings = render_setting,
		.image_spec = image_spec
	};

	nlohmann::json record_json;
	record.to_json(record_json);
	
	std::ofstream benchmark_file("benchmark.jsonl", std::ios::app);
	benchmark_file << record_json.dump() << std::endl;
}


std::string file_name { "benchmark-image.ppm" };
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
    const auto start_time = std::chrono::high_resolution_clock::now();
	const std::vector<color>& pixel_colors = ray_tracer::render(cam1, example_scene, image, render_settings);
    const auto end_time = std::chrono::high_resolution_clock::now();
    const std::chrono::duration<double> elapsed_time = end_time - start_time;

	// Write Image
	std::ofstream image_file;
	image_file.open(file_name);
	write_ppm(image_file, pixel_colors, image);

	record_benchmark(elapsed_time, render_settings, image);

	std::cout << "\nDone.\n" << "Elapsed render time: " << elapsed_time.count() << " seconds.\n";
}

