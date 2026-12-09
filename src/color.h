#ifndef COLOR_H
#define COLOR_H

#include "vec3.h"
#include <algorithm>
#include <cstdint>
#include <span>

using color = vec3;

inline void write_color(std::span<std::uint8_t, 3> out,
                        const color &pixel_color) noexcept {
  auto to_byte = [](double x) {
    return static_cast<std::uint8_t>(256 * std::clamp(x, 0.0, 0.999));
  };

  out[0] = to_byte(pixel_color.x());
  out[1] = to_byte(pixel_color.y());
  out[2] = to_byte(pixel_color.z());
}

#endif
