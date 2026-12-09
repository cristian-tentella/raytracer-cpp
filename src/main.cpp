#include "color.h"
#include "ray.h"
#include "vec3.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <print>
#include <stb/stb_image_write.h>
#include <vector>

[[nodiscard]] std::optional<double> hit_sphere(const point3 &center, double radius,
                                 const ray &r) noexcept {
  const vec3 oc = center - r.origin;
  const auto a = r.direction.length_squared();
  const auto h = dot(r.direction, oc);
  const auto c = oc.length_squared() - radius * radius;
  const auto discriminant = h * h - a * c;

  if (discriminant < 0) {
    return std::nullopt;
  }

  return (h - std::sqrt(discriminant)) / a;
}

[[nodiscard]] color ray_color(const ray &r) {
  const point3 center{0, 0, -1};
  if (const auto t = hit_sphere(center, 0.5, r); t && *t > 0.0) {
    vec3 N = unit_vector(r.at(*t) - center);
    return 0.5 * color{N.x() + 1, N.y() + 1, N.z() + 1};
  }

  vec3 unit_direction = unit_vector(r.direction);
  auto a = 0.5 * (unit_direction.y() + 1.0);
  return (1.0 - a) * color{1.0, 1.0, 1.0} + a * color{0.5, 0.7, 1.0};
}

int main() {
  constexpr auto aspect_ratio = 16.0 / 9.0;
  constexpr int image_width = 400;

  constexpr int image_height =
      std::max(1, static_cast<int>(image_width / aspect_ratio));

  constexpr auto focal_length = 1.0;
  constexpr auto viewport_height = 2.0;
  constexpr auto viewport_width =
      viewport_height * (static_cast<double>(image_width) / image_height);
  constexpr auto camera_center = point3{0, 0, 0};

  constexpr auto viewport_u = vec3{viewport_width, 0, 0};
  constexpr auto viewport_v = vec3{0, -viewport_height, 0};

  constexpr auto pixel_delta_u = viewport_u / image_width;
  constexpr auto pixel_delta_v = viewport_v / image_height;

  constexpr auto viewport_upper_left = camera_center -
                                       vec3{0, 0, focal_length} -
                                       viewport_u / 2 - viewport_v / 2;
  constexpr auto pixel00_loc =
      viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

  constexpr int image_components = 3;

  std::vector<std::uint8_t> pixels(image_width * image_height *
                                   image_components);

  for (int h = 0; h < image_height; ++h) {
    for (int w = 0; w < image_width; ++w) {
      const int i = (h * image_width + w) * image_components;

      auto pixel_center =
          pixel00_loc + (w * pixel_delta_u) + (h * pixel_delta_v);
      auto ray_direction = pixel_center - camera_center;
      ray r{camera_center, ray_direction};

      color pixel_color = ray_color(r);
      write_color(std::span{pixels}.subspan(i).first<3>(), pixel_color);
    }
  }

  if (!stbi_write_png("out.png", image_width, image_height, image_components,
                      pixels.data(), image_width * image_components)) {
    std::println(stderr, "error: could not write out.png");
    return EXIT_FAILURE;
  }
}
