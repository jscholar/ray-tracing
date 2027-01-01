# ray-tracing

This project is a first pass at learning and creating a ray tracing program in c++.

We closely follow Peter Shirleys, [*Ray Tracing in One Weekend*](https://raytracing.github.io/books/RayTracingInOneWeekend.html), with
possible continuation into Shirley's next book(s) in the [series](https://raytracing.github.io/).

![](./examples/example-image-2.png)

## Building

Requirements:
- CMake 4.3 or later
- A C++20-compatible compiler
- A supported build system (e.g. Ninja or Make)

From the repository root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The project defines two executable targets:
- `ray_tracing` — renders the example scene.
- `benchmark` — benchmarks the renderer.
