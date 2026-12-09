#ifndef COLOR_H
#define COLOR_H

#include "vec3.h"
#include <cstdint>
#include <span>

using color = vec3;

inline void write_color(std::span<std::uint8_t, 3> out, const color &pixel_color) {
  out[0] = static_cast<std::uint8_t>(255.99 * pixel_color.x());
  out[1] = static_cast<std::uint8_t>(255.99 * pixel_color.y());
  out[2] = static_cast<std::uint8_t>(255.99 * pixel_color.z());
}

#endif
