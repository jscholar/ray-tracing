#include "json_conversions.h"
#include <nlohmann/json.hpp>

// RenderSettings
#include "rendering/render_settings.h"
void to_json(nlohmann::json& json, const RenderSettings& settings)
{
    json = nlohmann::json{
        {"num_samples", settings.num_samples},
        {"max_bounces", settings.max_bounces}
    };
}
void from_json(const nlohmann::json& json, RenderSettings& settings)
{
    json.at("num_samples").get_to(settings.num_samples);
    json.at("max_bounces").get_to(settings.max_bounces);
}

// ImageSpec
#include "rendering/image_spec.h"
void to_json(nlohmann::json& json, const ImageSpec& spec)
{
    json = nlohmann::json{
        {"width_pixels", spec.width},
        {"height_pixels", spec.height}
    };
}
void from_json(const nlohmann::json& json, ImageSpec& spec)
{
    json.at("width_pixels").get_to(spec.width);
    json.at("height_pixels").get_to(spec.height);
}