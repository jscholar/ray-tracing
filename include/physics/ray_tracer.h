#pragma once

#include "physics/vec3.h"
#include "config/render_settings.h"
#include "config/image_spec.h"
#include "camera.h"

#include <vector>

class ray;
class hittable;
class material;

namespace ray_tracer {
	/**
	 * @brief The meat and potatoes babyyyy LET'S GOO!!!
	 * @param r 
	 * @param hittable_entity 
	 * @param bounce 
	 * @param max_bounces 
	 */
	color ray_color(const ray& r, const hittable& hittable_entity, int bounce, const int& max_bounces);


	vec3 ray_scatter(vec3& incoming_direction, const material& material_hit, vec3& surface_normal);


	/**
	 * @brief Skybox color for a given ray
	*/
	color ray_skybox(const ray& r);

	std::vector<color> render(const camera& cam, const hittable& hittable_entity, const ImageSpec& image, const RenderSettings& render_settings);
}
