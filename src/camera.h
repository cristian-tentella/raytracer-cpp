#ifndef CAMERA_H
#define CAMERA_H

#include "color.h"
#include "hittable.h"
#include "interval.h"
#include "material.h"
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
  int samples_per_pixel = 10;
  int max_depth = 10;

  [[nodiscard]] bool render(const hittable& world, const char* filename) {
    initialize();

    std::vector<std::uint8_t> pixels(image_width * image_height *
                                     image_components);

    for (int h = 0; h < image_height; ++h) {
      for (int w = 0; w < image_width; ++w) {
        const int i = (h * image_width + w) * image_components;

        color pixel_color{};
        for (int sample = 0; sample < samples_per_pixel; ++sample) {
          auto r = get_ray(w, h);
          pixel_color += ray_color(r, max_depth, world);
        }

        write_color(std::span{pixels}.subspan(i).first<3>(),
                    pixel_samples_scale * pixel_color);
      }
    }

    return stbi_write_png(filename, image_width, image_height, image_components,
                          pixels.data(), image_width * image_components) != 0;
  }

private:
  static constexpr int image_components = 3;

  int image_height{};
  double pixel_samples_scale{};
  point3 center{};
  point3 pixel00_loc{};
  vec3 pixel_delta_u{};
  vec3 pixel_delta_v{};

  void initialize() noexcept {
    image_height = std::max(1, static_cast<int>(image_width / aspect_ratio));

    pixel_samples_scale = 1.0 / samples_per_pixel;

    center = point3{0, 0, 0};

    constexpr auto focal_length = 1.0;
    constexpr auto viewport_height = 2.0;
    const auto viewport_width =
        viewport_height * (static_cast<double>(image_width) / image_height);

    const vec3 viewport_u{viewport_width, 0, 0};
    const vec3 viewport_v{0, -viewport_height, 0};

    pixel_delta_u = viewport_u / image_width;
    pixel_delta_v = viewport_v / image_height;

    const auto viewport_upper_left =
        center - vec3{0, 0, focal_length} - viewport_u / 2 - viewport_v / 2;
    pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);
  }

  [[nodiscard]] ray get_ray(int w, int h) const {
    const vec3 offset = sample_square();
    const auto pixel_sample = pixel00_loc + ((w + offset.x()) * pixel_delta_u) +
                              ((h + offset.y()) * pixel_delta_v);

    return ray{center, pixel_sample - center};
  }

  [[nodiscard]] static vec3 sample_square() {
    return vec3{random_double() - 0.5, random_double() - 0.5, 0};
  }

  [[nodiscard]] static color ray_color(const ray& r, int depth,
                                       const hittable& world) {
    if (depth <= 0) {
      return color{0.0, 0.0, 0.0};
    }

    if (const auto rec = world.hit(r, interval{0.001, infinity})) {
      if (const auto scatter_record = rec->mat->scatter(r, *rec)) {
        return scatter_record->attenuation *
               ray_color(scatter_record->scattered, depth - 1, world);
      }

      return color{0.0, 0.0, 0.0};
    }

    const vec3 unit_direction = unit_vector(r.direction);
    const auto a = 0.5 * (unit_direction.y() + 1.0);
    return (1.0 - a) * color{1.0, 1.0, 1.0} + a * color{0.5, 0.7, 1.0};
  }
};

#endif
