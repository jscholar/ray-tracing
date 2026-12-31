#include "scenes/example_scene.h"

#include "scene/material.h"
#include "scene/sphere.h"
#include "scene/hit_list.h"
#include "scene/hittable.h"
#include "math/vec3.h"

#include <memory>
#include <vector>

hit_list create_example_scene() {
	// Materials
	auto mat_stone = std::make_shared<stone>();
	auto mat_grass = std::make_shared<grass>();
	auto mat_ocean = std::make_shared<ocean>();
	auto mat_fluorescent = std::make_shared<fluorescent_white>();
	auto mat_gold = std::make_shared<gold>();
	auto mat_metal = std::make_shared<metal>();

	// Objects
	std::shared_ptr<sphere> sphere2 = std::make_shared<sphere>(sphere(point3(0, 1, -8.5), 1.5, color(0.0, 1.0, 0.0), mat_gold));
	std::shared_ptr<sphere> sphere3 = std::make_shared<sphere>(sphere(point3(-2.5, 0.5, -10), 1.0, color(0.0, 1.0, 0.0), mat_metal));
	std::shared_ptr<sphere> sphere5 = std::make_shared<sphere>(sphere(point3(0.25, -0.25, -6.5), 0.25, color(0.0, 1.0, 0.0), mat_metal));

	std::shared_ptr<sphere> hill1 = std::make_shared<sphere>(sphere(point3(3.5, -1.25, -4.5), 1.3, color(0.0, 1.0, 0.0), mat_grass));

	std::shared_ptr<sphere> mountain1 = std::make_shared<sphere>(sphere(point3(-25, -15, -30), 30, color(0.0, 1.0, 0.0), mat_stone));

	std::shared_ptr<sphere> moon = std::make_shared<sphere>(sphere(point3(25, 15, -75), 15.0, color(0.0, 1.0, 0.0), mat_fluorescent));
	std::shared_ptr<sphere> moon2 = std::make_shared<sphere>(sphere(point3(55, 23, -75), 5.0, color(0.0, 1.0, 0.0), mat_metal));
	std::shared_ptr<sphere> earth = std::make_shared<sphere>(sphere(point3(0, -200.5, -1), 200.0, color(0.0, 1.0, 0.0), mat_ocean));

	std::vector<std::shared_ptr<hittable>> sphere_vec = { sphere2, sphere3, sphere5, hill1, mountain1, earth, moon, moon2 };
	return hit_list(sphere_vec);
}