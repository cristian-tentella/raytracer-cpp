#ifndef MATERIAL_H
#define MATERIAL_H

#include "color.h"
#include "hittable.h"
#include "ray.h"
#include "vec3.h"
#include <algorithm>
#include <optional>

struct scatter_record {
  color attenuation{};
  ray scattered{};
};

class material {
public:
  virtual ~material() = default;

  [[nodiscard]] virtual std::optional<scatter_record>
  scatter(const ray& r_in, const hit_record& rec) const = 0;
};

class lambertian final : public material {
public:
  explicit lambertian(const color& albedo) : albedo{albedo} {}

  [[nodiscard]] std::optional<scatter_record>
  scatter(const ray& r_in, const hit_record& rec) const override {
    auto scatter_direction = rec.normal + random_unit_vector();

    if (scatter_direction.near_zero()) {
      scatter_direction = rec.normal;
    }

    return scatter_record{.attenuation = albedo,
                          .scattered = ray{rec.p, scatter_direction}};
  }

private:
  color albedo;
};

class metal final : public material {
public:
  metal(const color& albedo, double fuzz)
      : albedo{albedo}, fuzz{std::min(fuzz, 1.0)} {}

  [[nodiscard]] std::optional<scatter_record>
  scatter(const ray& r_in, const hit_record& rec) const override {
    const auto reflected = unit_vector(reflect(r_in.direction, rec.normal)) +
                           fuzz * random_unit_vector();

    if (dot(reflected, rec.normal) <= 0.0) {
      return std::nullopt;
    }

    return scatter_record{.attenuation = albedo,
                          .scattered = ray{rec.p, reflected}};
  }

private:
  color albedo;
  double fuzz;
};

#endif
