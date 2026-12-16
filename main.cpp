#include "src/geometry/cube.h"
#include "src/geometry/sphere.h"
#include "src/core/ray.h"
#include "src/core/color.h"
#include "src/camera/camera.h"
#include "src/materials/lambertian.h"
#include "src/materials/metal.h"
#include "src/materials/dielectric.h"
#include "src/geometry/hittable_list.h"
#include "src/bvh_tree/bvh.h"
#include "src/geometry/quad.h"
#include "src/materials/diffuse.h"
#include "src/geometry/triangle.h"
#include "src/io/parse_obj.cpp"
#include "src/materials/ready_made_materials.cpp"

void scene1 (std::string outfile) {
    // light
    auto my_light = std::make_shared<quad>(point3(-0.5, 1.95, 1), vec3(1, 0, 0), vec3(0, 0, 1), light);
    // Camera
    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = 400;
    cam.sample_per_pixel = 100;
    cam.max_depth         = 50;

    cam.vfov     = 80;
    cam.lookfrom = point3(0,0,6.25);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);
    cam.background = color(0.7, 0.8, 1.0);

    cam.defocus_angle = 0;
    cam.light_quad = my_light;
    std::vector<int> values(10000);
    auto start = std::chrono::high_resolution_clock::now();

    // World
    hittable_list world;
    
    // Cornell Box
    world.add(std::make_shared<quad>(point3(-2,-2, 0), vec3(0, 0, 4), vec3(0, 4, 0), red_lambertian)); // left
    world.add(std::make_shared<quad>(point3(-2,-2, 0), vec3(4, 0, 0), vec3(0, 4, 0), lime_lambertian)); // back
    world.add(std::make_shared<quad>(point3( 2,-2, 0), vec3(0, 4, 0), vec3(0, 0, 4), purple_lambertian)); // right
    world.add(std::make_shared<quad>(point3(-2, 2, 0), vec3(4, 0, 0), vec3(0, 0, 4), offwhite_lambertian)); // top
    world.add(std::make_shared<quad>(point3(-2,-2, 0), vec3(4, 0, 0), vec3(0, 0, 4), turquoise_lambertian)); // down

    // Light Source
    world.add(my_light); // top

    // Objects
    double half_edge1 = 0.5;
    double rad1 = 0.5;
    double rad2 = 0.1;
    double center_base_cube1 = -2 + half_edge1;
    double center_base_sphere1 = -2 + rad1;
    double center_base_sphere2 = -2 + rad2;

    // cube cube(point3 c, double el, std::shared_ptr<material> m) 
    world.add(std::make_shared<cube>(point3(-2 + rad1,center_base_cube1, 2), half_edge1 * 2, metal_mat));
    world.add(std::make_shared<cube>(point3(0, center_base_cube1, half_edge1), half_edge1 * 2, red_lambertian));

    // sphere
    world.add(std::make_shared<sphere>(point3(-2 + rad1, center_base_cube1 + half_edge1 + rad1, 2.3), rad1, glass_mat));
    world.add(std::make_shared<sphere>(point3(1, center_base_cube1, 2), rad1, pink_lambertian));
    for (int i = 1; i < 3; ++i) {
        world.add(std::make_shared<sphere>(point3(-1.5 + rad2 + i/2, center_base_sphere2, 3.1), rad2, purple_lambertian));
    }

    // from models
    std::ifstream infile("../models/monkey.obj");
    std::vector<std::shared_ptr<hittable>> tri = read_obj(infile, pink_lambertian);
    for (const auto& mesh: tri) {
        world.add(mesh);
    }

    // Build world with bvh
    auto bvh_world = std::make_shared<bvh_node>(world);

    // cam.render(world);
    
    cam.render(*bvh_world, outfile);
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
    std::cout << "Done rendering after " << duration.count() << " microseconds" << std::endl;
}

void scene2 (std::string outfile) {
    // light
    auto my_light = std::make_shared<quad>(point3(-0.5, 1.95, 1), vec3(1, 0, 0), vec3(0, 0, 1), light);
    // Camera
    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = 400;
    cam.sample_per_pixel = 100;
    cam.max_depth         = 50;

    cam.vfov     = 90;
    cam.lookfrom = point3(0,0.75,7);
    cam.lookat   = point3(0,0,0);
    cam.vup      = vec3(0,1,0);
    cam.background = color(0.7, 0.8, 1.0);

    cam.defocus_angle = 0;
    cam.light_quad = my_light;
    std::vector<int> values(10000);
    auto start = std::chrono::high_resolution_clock::now();

    // World
    hittable_list world;
    
    // Cornell Box
    // world.add(std::make_shared<quad>(point3(-2,-2, 0), vec3(0, 0, 4), vec3(0, 4, 0), red_lambertian)); // left
    world.add(std::make_shared<quad>(point3(-2,-2, 0), vec3(4, 0, 0), vec3(0, 4, 0), lime_lambertian)); // back
    // world.add(std::make_shared<quad>(point3( 2,-2, 0), vec3(0, 4, 0), vec3(0, 0, 4), purple_lambertian)); // right
    world.add(std::make_shared<quad>(point3(-2, 2, 0), vec3(4, 0, 0), vec3(0, 0, 4), offwhite_lambertian)); // top
    world.add(std::make_shared<quad>(point3(-2,-2, 0), vec3(4, 0, 0), vec3(0, 0, 4), turquoise_lambertian)); // down

    // Light Source
    world.add(my_light); // top

    // Objects
    double half_edge1 = 0.5;
    double rad1 = 0.5;
    double rad2 = 0.1;
    double center_base_cube1 = -2 + half_edge1;
    double center_base_sphere1 = -2 + rad1;
    double center_base_sphere2 = -2 + rad2;

    // cube cube(point3 c, double el, std::shared_ptr<material> m) 
    world.add(std::make_shared<cube>(point3(-2 + rad1,center_base_cube1, 2), half_edge1 * 2, metal_mat));
    world.add(std::make_shared<cube>(point3(0, center_base_cube1, half_edge1), half_edge1 * 2, red_lambertian));

    // sphere
    world.add(std::make_shared<sphere>(point3(-2 + rad1, center_base_cube1 + half_edge1 + rad1, 2.3), rad1, glass_mat));
    world.add(std::make_shared<sphere>(point3(1, center_base_cube1, 2), rad1, pink_lambertian));
    for (int i = 1; i < 3; ++i) {
        world.add(std::make_shared<sphere>(point3(-1.5 + rad2 + i/2, center_base_sphere2, 3.1), rad2, purple_lambertian));
    }

    // from models
    std::ifstream infile("../models/monkey.obj");
    std::vector<std::shared_ptr<hittable>> tri = read_obj(infile, pink_lambertian);
    for (const auto& mesh: tri) {
        world.add(mesh);
    }

    // Build world with bvh
    auto bvh_world = std::make_shared<bvh_node>(world);
    cam.render(*bvh_world, outfile);
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
    std::cout << "Done rendering after " << duration.count() << " microseconds" << std::endl;
}

void simple_scene_with_no_light(std::string outfile) {
    camera cam;

    cam.aspect_ratio      = 1.0;
    cam.image_width       = 400;
    cam.sample_per_pixel = 100;
    cam.max_depth         = 50;

    cam.vfov     = 40;
    cam.lookfrom = point3(278, 278, -800);
    cam.lookat   = point3(278, 278, 0);
    cam.vup      = vec3(0,1,0);
    cam.background = color(0.7, 0.8, 1.0);

    cam.defocus_angle = 0;
    std::vector<int> values(10000);
    auto start = std::chrono::high_resolution_clock::now();
    hittable_list world;
    world.add(std::make_shared<sphere>(point3(270, 278 - 1000, 0), 1000, lime_lambertian)); // ground
    world.add(std::make_shared<sphere>(point3(270, 278 + 100, -20), 100, metal_mat));
    for (int i = 0; i < 5; ++i) {
        world.add(std::make_shared<sphere>(point3(270 + (i - 2) * 35, 278 + 10, -150), 10, red_lambertian));
    }
    auto bvh_world = std::make_shared<bvh_node>(world);
    cam.render(*bvh_world, outfile);
    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
    std::cout << "Done rendering a simple scene with no light after " << duration.count() << " microseconds" << std::endl;
}

void scene3(std::string outfile) {
    // Overhead light
    auto my_light = std::make_shared<quad>(point3(-2, 8, -2), vec3(4, 0, 0), vec3(0, 0, 4), light);

    // Camera
    camera cam;
    cam.aspect_ratio     = 1.0;
    cam.image_width      = 400;
    cam.sample_per_pixel = 100;
    cam.max_depth        = 50;

    cam.vfov     = 60;
    cam.lookfrom = point3(0, 2.8, 9.5);
    cam.lookat   = point3(0, 0.8, 0);
    cam.vup      = vec3(0, 1, 0);
    cam.background = color(0.7, 0.8, 1.0);

    cam.defocus_angle = 0;
    cam.light_quad = my_light;

    auto start = std::chrono::high_resolution_clock::now();

    // World (no Cornell box)
    hittable_list world;

    // Ground: pink lambertian quad at y = 0
    world.add(std::make_shared<quad>(point3(-15, 0, 15), vec3(30, 0, 0), vec3(0, 0, -30), pink_lambertian));

    // Light source
    world.add(my_light);

    // Glass cube placed in the middle on top of the ground quad
    double cube_edge = 2.0;
    world.add(std::make_shared<cube>(point3(0, cube_edge / 2.0, 0), cube_edge, glass_mat));

    // Purple lambertian sphere in front of the cube
    double purple_radius = 0.5;
    world.add(std::make_shared<sphere>(point3(0, purple_radius, 2.2), purple_radius, purple_lambertian));

    // 3 metal spheres with radius = 1/5 of the cube edge placed in a diagonal line
    double metal_sphere_radius = cube_edge / 5.0;
    for (int i = 0; i < 3; ++i) {
        world.add(std::make_shared<sphere>(
            point3(1.6 + i * 0.8, metal_sphere_radius, 1.2 - i * 0.8),
            metal_sphere_radius,
            metal_mat
        ));
    }

    // One metal cube next to one of the metal spheres
    double metal_cube_edge = 0.8;
    world.add(std::make_shared<cube>(point3(4.2, metal_cube_edge / 2.0, -0.4), metal_cube_edge, metal_mat));

    auto bvh_world = std::make_shared<bvh_node>(world);
    cam.render(*bvh_world, outfile);

    auto stop = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
    std::cout << "Done rendering scene3 after " << duration.count() << " microseconds" << std::endl;
}

int main() {
    // std::string output_path1 = "render_world1.ppm";
    // std::string output_path2 = "render_world2.ppm";
    // std::string output_path3 = "render_world3.ppm";
    std::string output_path4 = "render_world4.ppm";
    // scene1(output_path1);
    // scene2(output_path2);
    // simple_scene_with_no_light(output_path3);
    scene3(output_path4);
    return 0;
}