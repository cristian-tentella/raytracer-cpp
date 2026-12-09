#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "ray.h"
#include "vec3.h"
#include <algorithm>
#include <cmath>
#include <optional>

class sphere final : public hittable {
public:
  sphere(const point3 &c, double r) : center{c}, radius{std::max(0.0, r)} {}

  [[nodiscard]] std::optional<hit_record> hit(const ray &r, double ray_tmin,
                                              double ray_tmax) const override {
    const vec3 oc = center - r.origin;
    const auto a = r.direction.length_squared();
    const auto h = dot(r.direction, oc);
    const auto c = oc.length_squared() - radius * radius;

    const auto discriminant = h * h - a * c;
    if (discriminant < 0) {
      return std::nullopt;
    }

    const auto sqrtd = std::sqrt(discriminant);
    const auto in_range = [&](double t) {
      return ray_tmin < t && t < ray_tmax;
    };

    auto root = (h - sqrtd) / a;
    if (!in_range(root)) {
      root = (h + sqrtd) / a;
      if (!in_range(root)) {
        return std::nullopt;
      }
    }

    hit_record rec{.p = r.at(root), .t = root};
    const vec3 outward_normal = (rec.p - center) / radius;
    rec.set_face_normal(r, outward_normal);

    return rec;
  }

private:
  point3 center;
  double radius;
};

#endif
