# raytracer

A small CPU path tracer in C++20, following the ideas of Peter Shirley et al.'s
[Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html).
It renders spheres with diffuse, metal and glass materials, with anti-aliasing and
depth of field, using several threads, and writes binary PPM.

![sample render](docs/sample.png)

The image is the `spheres` scene at 1200x675 with 90 samples per pixel, converted
to PNG afterwards.

## Build

Needs CMake 3.20 or newer and a C++20 compiler with `std::jthread`. GoogleTest and
Google Benchmark are downloaded during configure.

    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release
    ctest --test-dir build -C Release

Options: `RT_BUILD_TESTS` and `RT_BUILD_BENCHMARKS` (both on by default), and
`RT_ENABLE_ASAN` (off), which adds AddressSanitizer and, outside MSVC, UBSan.

## Run

    build/raytracer --scene spheres --width 1200 --samples 90 -o out.ppm
    build/bench/rt_bench

`--help` lists all options. The other scene, `small`, has one sphere of each
material and renders in much less time. With multi-config generators such as
Visual Studio the binaries are in a `Release` subdirectory.

## How it works

- `renderer` casts jittered rays through each pixel and follows every path in a
  loop, multiplying up attenuation until it escapes to the sky (the only light
  source) or runs out of depth.
- `material` is a `std::variant` of the three material types. The set is closed,
  so there is no virtual hierarchy and spheres can hold their material by value.
- `camera` is a thin lens model: ray origins are spread over the aperture and all
  rays for a given image point meet on the focus plane.
- Threads take whole rows from an atomic counter. Row costs differ a lot, so this
  balances better than splitting the image into one block per thread.
- Every pixel gets its own random generator, seeded from `--seed` and the pixel
  index. The output therefore doesn't depend on the thread count or on how rows
  were scheduled. It can still differ between compilers or platforms because of
  floating point and math library differences.

## Limitations

- Intersection is a linear search over all spheres. That is tolerable for a few
  hundred; more would need a BVH.
- Spheres only, no textures and no light sources other than the sky.
- No tone mapping, just clamping and a 1/2.2 gamma curve.
- The output file is opened before rendering starts, so interrupting a render
  leaves an empty file behind.
