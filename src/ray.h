#ifndef RAY_H
#define RAY_H

#include "vec3.h"

struct ray {
  point3 origin{};
  vec3 direction{};

  [[nodiscard]] constexpr point3 at(double t) const noexcept {
    return origin + t * direction;
  }
};

#endif
