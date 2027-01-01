cmake_minimum_required(VERSION 4.3.0)

project(ray_tracing LANGUAGES CXX)

include(FetchContent)

## Ensure that the compiler does not use any extensions to the C++ standard
set(CMAKE_CXX_EXTENSIONS off)

FetchContent_Declare(json
    GIT_REPOSITORY https://github.com/nlohmann/json
    GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(json)

add_library(ray_tracing_core STATIC
    src/io/color.cpp
    src/scene/hit_list.cpp
    src/scene/hittable.cpp
    src/scene/hittable_object.cpp
    src/scene/material.cpp
    src/scene/sphere.cpp
    src/math/math_utils.cpp
    src/math/ray.cpp
    src/rendering/ray_tracer.cpp
    src/scene/scattering.cpp
    src/math/vec3.cpp
    src/rendering/camera.cpp
    src/rendering/image_spec.cpp
    src/io/ppm.cpp
)
target_include_directories(ray_tracing_core PUBLIC src scenes)
target_compile_features(ray_tracing_core PUBLIC cxx_std_20)


add_executable(ray_tracing
    apps/render.cpp
    scenes/example_scene.cpp
)
target_include_directories(ray_tracing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ray_tracing PRIVATE ray_tracing_core)

add_executable(benchmark
    apps/benchmark.cpp
    scenes/example_scene.cpp
    src/io/json_conversions.cpp
)
target_compile_definitions(benchmark PRIVATE BUILD_CONFIG="$<CONFIG>")
target_include_directories(benchmark PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(benchmark PRIVATE ray_tracing_core nlohmann_json::nlohmann_json)
