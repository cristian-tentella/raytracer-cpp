#ifndef HITTABLE_H
#define HITTABLE_H

#include "ray.h"
#include "vec3.h"
#include <optional>

struct hit_record {
  point3 p{};
  vec3 normal{};
  double t{};
};

class hittable {
public:
  virtual ~hittable() = default;

  [[nodiscard]] virtual std::optional<hit_record> hit(const ray &r, double ray_tmin, double ray_tmax) const = 0;
protected:
  hittable() = default;
  hittable(const hittable&) = default;
  hittable &operator=(const hittable&) = default;
};

#endif
