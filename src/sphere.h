#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "ray.h"
#include "vec3.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <optional>
#include <utility>

class sphere final : public hittable {
public:
  sphere(const point3& c, double r, std::shared_ptr<material> mat)
      : center{c}, radius{std::max(0.0, r)}, mat{std::move(mat)} {}

  [[nodiscard]] std::optional<hit_record> hit(const ray& r,
                                              interval ray_t) const override {
    const vec3 oc = center - r.origin;
    const auto a = r.direction.length_squared();
    const auto h = dot(r.direction, oc);
    const auto c = oc.length_squared() - radius * radius;

    const auto discriminant = h * h - a * c;
    if (discriminant < 0) {
      return std::nullopt;
    }

    const auto sqrtd = std::sqrt(discriminant);

    auto root = (h - sqrtd) / a;
    if (!ray_t.surrounds(root)) {
      root = (h + sqrtd) / a;
      if (!ray_t.surrounds(root)) {
        return std::nullopt;
      }
    }

    hit_record rec{.p = r.at(root), .mat = mat.get(), .t = root};
    const vec3 outward_normal = (rec.p - center) / radius;
    rec.set_face_normal(r, outward_normal);

    return rec;
  }

private:
  point3 center;
  double radius;
  std::shared_ptr<const material> mat;
};

#endif
