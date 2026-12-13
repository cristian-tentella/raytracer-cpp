#ifndef HITTABLE_H
#define HITTABLE_H

#include "interval.h"
#include "ray.h"
#include "vec3.h"
#include <memory>
#include <optional>

class material;

struct hit_record {
  point3 p{};
  vec3 normal{};
  std::shared_ptr<material> mat{};
  double t{};
  bool front_face{};

  void set_face_normal(const ray& r, const vec3& outward_normal) {
    front_face = dot(r.direction, outward_normal) < 0;
    normal = front_face ? outward_normal : -outward_normal;
  }
};

class hittable {
public:
  virtual ~hittable() = default;

  [[nodiscard]] virtual std::optional<hit_record> hit(const ray& r,
                                                      interval ray_t) const = 0;

protected:
  hittable() = default;
  hittable(const hittable&) = default;
  hittable& operator=(const hittable&) = default;
};

#endif
