cmake_minimum_required(VERSION 4.3.0)

project(ray_tracing LANGUAGES CXX)

add_executable(ray_tracing
    apps/render/main.cpp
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
    scenes/example_scene.cpp
)

target_include_directories(ray_tracing PRIVATE src ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(ray_tracing PRIVATE cxx_std_20)

## Ensure that the compiler does not use any extensions to the C++ standard
set_target_properties(ray_tracing PROPERTIES CXX_EXTENSIONS off)
