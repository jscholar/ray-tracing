#pragma once

#include <nlohmann/json.hpp>

// RenderSettings
#include "rendering/render_settings.h"
void to_json(nlohmann::json& json, const RenderSettings& settings);
void from_json(const nlohmann::json& json, RenderSettings& settings);