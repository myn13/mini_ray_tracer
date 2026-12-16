# Ray Tracer (C++17)

## Overview

A multithreaded CPU ray/path tracer written in C++17 that renders 3D scenes into `.ppm` images. It supports geometric primitives, Wavefront `.obj` meshes, physically inspired materials, area-light sampling, BVH acceleration, and tile-based adaptive sampling across several built-in scenes (`scene1`, `scene2`, `scene3`, and `simple_scene_with_no_light`).

## Features

### Geometry & Scene Primitives
- **Primitives**: `sphere`, axis-aligned `cube`, `quad`, and `triangle` implementing the `hittable` interface.
- **Mesh Loading**: Wavefront `.obj` parser (`read_obj`) converting triangular and quad faces into renderable `triangle` meshes (including `models/monkey.obj` and `models/pyramid.obj`).

### Materials & Lighting
- **Lambertian (`lambertian`)**: Diffuse surfaces with cosine-weighted hemisphere sampling and direct light importance sampling.
- **Metal (`metal`)**: Specular reflection with configurable fuzziness.
- **Dielectric (`dielectric`)**: Glass/refraction using Snell's law and Schlick's Fresnel approximation.
- **Diffuse Light (`diffuse_light`)**: Emissive area light sources (`quad`) for direct illumination.
- **Ready-Made Presets**: Preconfigured shared material instances in `src/materials/ready_made_materials.cpp`.

### Camera & Rendering Pipeline
- **Perspective Camera**: Configurable `aspect_ratio`, `image_width`, `vfov`, `lookfrom`, `lookat`, `vup`, `defocus_angle`, `focus_distance`, `max_depth`, and `background`.
- **Adaptive Sampling**: Batched per-pixel sampling up to `sample_per_pixel` with variance-based early stopping (`compute_color_variance`).
- **Output**: Gamma-corrected RGB output written to ASCII PPM (`P3`) files.

### Acceleration & Performance
- **BVH (`bvh_node`)**: Binary Bounding Volume Hierarchy built by splitting along the longest axis of the combined `aabb`.
- **Multithreading**: Image partitioned into 32×32 pixel `tile` chunks and rendered concurrently across hardware threads using `std::thread` and thread-local RNGs.

## Codebase Structure

```text
Ray Tracer/
├── .gitignore                          # Ignores build artifacts, Catch2/, IDE folders, and macOS metadata
├── CMakeLists.txt                      # CMake build configuration (C++17 standard, include paths, targets)
├── README.md                           # Project documentation and codebase overview
├── main.cpp                            # Entry point defining scenes (scene1, scene2, scene3, simple_scene_with_no_light) and rendering PPM output
├── notes.md                            # Development notes documenting design decisions across implementation phases
├── run.sh                              # Shell script to configure and compile the project inside build/
├── images/
│   ├── scene1.png                      # Rendered PNG preview of scene1 (converted from build/render_world1.ppm)
│   ├── scene2.png                      # Rendered PNG preview of scene2 (converted from build/render_world2.ppm)
│   ├── scene3.png                      # Rendered PNG preview of scene3 (converted from build/render_world4.ppm)
│   └── simple_scene_with_no_light.png  # Rendered PNG preview of simple_scene_with_no_light (converted from build/render_world3.ppm)
├── models/
│   ├── Untitled.mtl                    # Material template library file exported alongside the 3D models
│   ├── monkey.obj                      # Wavefront OBJ 3D mesh for the monkey model
│   └── pyramid.obj                     # Wavefront OBJ 3D mesh for the pyramid model
├── src/
│   ├── bvh_tree/
│   │   ├── aabb.h                      # Axis-aligned bounding box (aabb) with slab intersection, padding, and box union helpers
│   │   ├── bvh.h                       # Bounding Volume Hierarchy (bvh_node) for spatial partitioning and fast ray traversal
│   │   └── test_aabb.cpp               # Standalone scratch driver for checking aabb longest-axis and combine behavior
│   ├── camera/
│   │   ├── camera.h                    # Perspective camera, path-tracing loop, direct/cosine sampling, adaptive variance stopping, and multithreaded rendering
│   │   ├── tiles.h                     # tile struct and compute_tile_list helper for splitting images into render tiles
│   │   └── test_tiles.cpp              # Standalone scratch driver for verifying compute_tile_list output
│   ├── core/
│   │   ├── color.h                     # RGB color class, arithmetic operators, decimal_to_color, and named color constants
│   │   ├── constant.h                  # Global mathematical constants (PI and INF)
│   │   ├── ray.h                       # ray class storing origin, direction, and at(t) point evaluation
│   │   └── vec3.h                      # 3D vector (vec3 / point3) arithmetic, dot/cross products, reflect_vector, and refract helpers
│   ├── geometry/
│   │   ├── cube.h                      # Axis-aligned cube primitive with slab intersection and bounding box
│   │   ├── hittable.h                  # Abstract hittable interface and hit_record struct with front-face normal orientation
│   │   ├── hittable_list.h             # hittable_list container holding scene objects and computing their combined bounding box
│   │   ├── quad.h                      # Planar quad primitive with ray intersection, area calculation, and light-sampling PDF helpers
│   │   ├── sphere.h                    # sphere primitive with quadratic ray-sphere intersection and bounding box
│   │   └── triangle.h                  # triangle primitive with barycentric hit testing and bounding box
│   ├── io/
│   │   ├── fill_color.cpp              # Gamma-corrected color scaling and pixel buffer / PPM stream writers
│   │   └── parse_obj.cpp               # Wavefront .obj parser converting vertex and face records into triangle primitives
│   ├── materials/
│   │   ├── dielectric.h                # Refractive dielectric (glass) material with total internal reflection and Schlick reflectance
│   │   ├── diffuse.h                   # Emissive diffuse_light material for area light sources
│   │   ├── lambertian.h                # Diffuse lambertian material with random unit-vector scattering
│   │   ├── material.h                  # Abstract material base class defining scatter and emitted interfaces
│   │   ├── metal.h                     # Reflective metal material with configurable fuzziness
│   │   └── ready_made_materials.cpp    # Pre-instantiated shared material presets (red_lambertian, metal_mat, glass_mat, light, etc.)
│   └── math/
│       ├── angle.h                     # degree_to_radian and radian_to_degree conversion helpers
│       ├── random_generator.h          # Thread-local mt19937 RNG and unit-disk, unit-sphere, and cosine-hemisphere sampling helpers
│       └── utils.cpp                   # Fresnel schlick reflectance helper
└── tests/
    ├── test_hittable.cpp               # Catch2 unit tests for sphere and cube ray intersection cases
    └── test_vec3.cpp                   # Catch2 unit tests for vec3 operators and length calculations
```

## Prerequisites

- C++17-compatible compiler (`clang++` or `g++`)
- CMake (≥ 3.16)
- `make`

## Build & Run

### Building with CMake

From the project root:

```bash
mkdir -p build
cd build
cmake ..
cmake --build . --target main
```

Or run the included helper script:

```bash
./run.sh
```

### Running the Renderer

Run the compiled executable from `build/` (so relative paths such as `../models/monkey.obj` resolve properly):

```bash
cd build
./main
```

By default, `main()` renders `scene3` to `build/render_world4.ppm`.

## Sample Scenes & Configuration

`main.cpp` defines four scenes:
- `scene1`: Cornell box containing cubes, spheres, an overhead area light, and `models/monkey.obj`.
- `scene2`: Partial Cornell box scene with open sides, cubes, spheres, and `models/monkey.obj`.
- `scene3`: Open scene on a pink `lambertian` ground `quad` with a central glass `cube`, a purple `lambertian` sphere in front, three diagonal metal spheres (`radius = 1/5` of the cube edge), and an adjacent metal `cube`.
- `simple_scene_with_no_light`: Ground sphere, large metal sphere (`radius = 100`), and five red `lambertian` spheres (`radius = 10`) in front, illuminated only by the sky background.

| `scene1` | `scene2` |
| :---: | :---: |
| ![scene1](images/scene1.png) | ![scene2](images/scene2.png) |
| **`scene3`** | **`simple_scene_with_no_light`** |
| ![scene3](images/scene3.png) | ![simple_scene_with_no_light](images/simple_scene_with_no_light.png) |

To switch the active scene or output path, edit `main()` in `main.cpp` and rebuild `main`. Camera parameters (`image_width`, `aspect_ratio`, `sample_per_pixel`, `max_depth`, `vfov`, `lookfrom`, `lookat`, `defocus_angle`, `background`) can be adjusted directly inside each scene function.

## Design Notes

See [notes.md](notes.md) for development notes covering the math types, BVH construction, multithreaded tile rendering, and thread-local random number generation.
