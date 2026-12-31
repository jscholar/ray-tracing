#include "rendering/ray_tracer.h"

#include "math/vec3.h"
#include "math/ray.h"
#include "scene/hittable.h"
#include "scene/hittable_object.h"
#include "scene/material.h"
#include "math/math_utils.h"

#include <memory>
#include <algorithm>
#include <vector>
#include <optional>

color ray_tracer::ray_color(const ray& r, const hittable& hittable_entity, int bounce, const int& max_bounces) {
	if (bounce <= max_bounces) {
		std::optional<hit_record> possible_hit = hittable_entity.find_hit(r, 0.001, 100.0);

		if (possible_hit.has_value()) {
			hit_record hrec = possible_hit.value();
			point3 p = r.at(hrec.t);

			// Get scatter 
			std::shared_ptr<material> mat = hrec.object_hit->p_material;
			ray s = ray(p, mat->get_bounce_direction(r.dir, hrec.normal));


			// ray s = ray(p, hrec.object_hit->*p_material->get_bounce_direction(hrec.object_hit->outward_normal_at(p)));

			// Get attenuation
			color attenuating_color = mat->get_reflectiveness();

			color new_color = ray_color(s, hittable_entity, bounce + 1, max_bounces);

			// Prevents white speckles
			new_color[0] = std::clamp(new_color[0], 0.0, 1.0);
			new_color[1] = std::clamp(new_color[1], 0.0, 1.0);
			new_color[2] = std::clamp(new_color[2], 0.0, 1.0);

			return attenuating_color * new_color;
			// return hrec.object_hit->p_material->get_reflectiveness() * ray_color(s, hittable_entity, bounce + 1);
		}
	}

	// The sky/background color
	vec3 unit_direction = unit_vector(r.direction());
	auto t = 0.5 * (unit_direction.y() + 1.0);
	return (1.0 - t) * color(0.08, 0.08, 0.25) + t * color(0.08, 0.08, 0.15);
}

vec3 ray_tracer::ray_scatter(vec3& incoming_direction, const material& material_hit, vec3& surface_normal) {
	return vec3();
}

std::vector<color> ray_tracer::render(const camera& cam, const hittable& hittable_entity, const ImageSpec& image, const RenderSettings& render_settings) {
	std::vector<color> pixel_colors(image.width * image.height);

	int pixel_index = 0;
	for (int j = image.height - 1; j >= 0; --j) {
		for (int i = 0; i < image.width; ++i) {

			color stacked_color = color(0, 0, 0);
			for (int sample_number = 0; sample_number < render_settings.num_samples; ++sample_number) {
				auto u = (i + math_utils::random_double()) / (image.width - 1);
				auto v = (j + math_utils::random_double()) / (image.height - 1);

				color pixel_color = ray_tracer::ray_color(cam.get_ray(u, v), hittable_entity, 0, render_settings.max_bounces);

				stacked_color += pixel_color;
			}

			stacked_color /= render_settings.num_samples;
			pixel_colors[pixel_index++] = stacked_color;
		}
	}

	return pixel_colors;
}