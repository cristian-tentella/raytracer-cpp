#include "camera.h"
#include "hittable_list.h"
#include "sphere.h"
#include "vec3.h"
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <print>

int main() {
  hittable_list world;
  world.add(std::make_unique<sphere>(point3{0, 0, -1}, 0.5));
  world.add(std::make_unique<sphere>(point3{0, -100.5, -1}, 100));

  camera cam;
  cam.aspect_ratio = 16.0 / 9.0;
  cam.image_width = 1200;
  cam.samples_per_pixel = 100;

  if (!cam.render(world, "out.png")) {
    std::println(stderr, "error: could not write out.png");
    return EXIT_FAILURE;
  }
}
