cmake_minimum_required(VERSION 4.3.0)

project(ray_tracing LANGUAGES CXX)

add_executable(ray_tracing
    src/main.cpp
    src/io/color.cpp
    src/objects/hit_list.cpp
    src/objects/hittable.cpp
    src/objects/hittable_object.cpp
    src/objects/material.cpp
    src/objects/sphere.cpp
    src/physics/math_utils.cpp
    src/physics/ray.cpp
    src/physics/ray_tracer.cpp
    src/physics/scattering.cpp
    src/physics/vec3.cpp
    src/camera.cpp
    src/config/image_spec.cpp
    src/io/ppm.cpp
    src/scene/example_scene.cpp
)

target_include_directories(ray_tracing PRIVATE include)
target_compile_features(ray_tracing PRIVATE cxx_std_20)

## Ensure that the compiler does not use any extensions to the C++ standard
set_target_properties(ray_tracing PROPERTIES CXX_EXTENSIONS off)
