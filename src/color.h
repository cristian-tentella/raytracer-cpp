#ifndef COLOR_H
#define COLOR_H

#include "interval.h"
#include "vec3.h"
#include <cmath>
#include <cstdint>
#include <span>

using color = vec3;

[[nodiscard]] inline double linear_to_gamma(double linear_component) noexcept {
  if (linear_component > 0) {
    return std::sqrt(linear_component);
  }

  return 0.0;
}

inline void write_color(std::span<std::uint8_t, 3> out,
                        const color& pixel_color) noexcept {
  const auto [r, g, b] = pixel_color.components;

  constexpr interval intensity{0.000, 0.999};
  auto to_byte = [&](double component) {
    return static_cast<std::uint8_t>(
        256 * intensity.clamp(linear_to_gamma(component)));
  };

  out[0] = to_byte(r);
  out[1] = to_byte(g);
  out[2] = to_byte(b);
}

#endif
