# ray-tracing

This project is a first pass at learning and creating a ray tracing program in c++.

We closely follow Peter Shirleys, [*Ray Tracing in One Weekend*](https://raytracing.github.io/books/RayTracingInOneWeekend.html), with
possible continuation into Shirley's next book(s) in the [series](https://raytracing.github.io/).

![](./examples/example-image-2.png)

## Getting Started

Use Python 3.7+, CMake 4.3+ and a C++17 compiler. Run these commands from the repository root.
On Windows, you can use `py -3` in place of `python3`.

```sh
python3 build.py
python3 build.py release -c gcc
python3 build.py relwithdebinfo -c clang -j 4
python3 build.py minsizerel -G "Unix Makefiles"
python3 build.py release -G "Visual Studio 17 2022" -A x64
```

The default build uses Debug and CMake's default tools. Selecting a compiler with
`-c gcc`, `-c clang` or `-c msvc` requires Ninja unless you supply another generator.
Run `-c msvc` from a Visual Studio Developer Command Prompt. With a Visual Studio
generator, omit `-c` and select either `-A Win32` or `-A x64`.

Each combination gets a separate directory under `build/`. Add `--clean` to
rebuild that combination or run `python3 build.py --help` for all options.
