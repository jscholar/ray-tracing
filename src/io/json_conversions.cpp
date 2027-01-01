#include "json_conversions.h"
#include <nlohmann/json.hpp>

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
