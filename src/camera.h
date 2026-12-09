#ifndef CAMERA_H
#define CAMERA_H

#include "color.h"
#include "hittable.h"
#include "interval.h"
#include "ray.h"
#include "utility.h"
#include "vec3.h"
#include <algorithm>
#include <cstdint>
#include <span>
#include <stb/stb_image_write.h>
#include <vector>

class camera {
public:
  double aspect_ratio = 1.0;
  int image_width = 100;

  [[nodiscard]] bool render(const hittable &world, const char *filename) {
    initialize();

    std::vector<std::uint8_t> pixels(image_width * image_height *
                                     image_components);

    for (int h = 0; h < image_height; ++h) {
      for (int w = 0; w < image_width; ++w) {
        const int i = (h * image_width + w) * image_components;

        const auto pixel_center =
            pixel00_loc + (w * pixel_delta_u) + (h * pixel_delta_v);
        const ray r{center, pixel_center - center};

        write_color(std::span{pixels}.subspan(i).first<3>(),
                    ray_color(r, world));
      }
    }

    return stbi_write_png(filename, image_width, image_height,
                          image_components, pixels.data(),
                          image_width * image_components) != 0;
  }

private:
  static constexpr int image_components = 3;

  int image_height{};
  point3 center{};
  point3 pixel00_loc{};
  vec3 pixel_delta_u{};
  vec3 pixel_delta_v{};

  void initialize() noexcept {
    image_height = std::max(1, static_cast<int>(image_width / aspect_ratio));

    center = point3{0, 0, 0};

    constexpr auto focal_length = 1.0;
    constexpr auto viewport_height = 2.0;
    const auto viewport_width =
        viewport_height * (static_cast<double>(image_width) / image_height);

    const vec3 viewport_u{viewport_width, 0, 0};
    const vec3 viewport_v{0, -viewport_height, 0};

    pixel_delta_u = viewport_u / image_width;
    pixel_delta_v = viewport_v / image_height;

    const auto viewport_upper_left = center - vec3{0, 0, focal_length} -
                                     viewport_u / 2 - viewport_v / 2;
    pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
  }

  [[nodiscard]] static color ray_color(const ray &r, const hittable &world) {
    if (const auto rec = world.hit(r, interval{0, infinity})) {
      return 0.5 * (rec->normal + color{1, 1, 1});
    }

    const vec3 unit_direction = unit_vector(r.direction);
    const auto a = 0.5 * (unit_direction.y() + 1.0);
    return (1.0 - a) * color{1.0, 1.0, 1.0} + a * color{0.5, 0.7, 1.0};
  }
};

#endif
