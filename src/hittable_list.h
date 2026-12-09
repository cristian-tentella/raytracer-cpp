#ifndef HITTABLE_LIST_H
#define HITTABLE_LIST_H

#include "hittable.h"

#include <memory>
#include <optional>
#include <vector>

struct hittable_list final : public hittable {
  std::vector<std::unique_ptr<hittable>> objects{};

  hittable_list() = default;
  explicit hittable_list(std::unique_ptr<hittable> object) {
    add(std::move(object));
  }

  void clear() noexcept { objects.clear(); }

  void add(std::unique_ptr<hittable> object) {
    objects.push_back(std::move(object));
  }

  [[nodiscard]] std::optional<hit_record> hit(const ray &r, double ray_tmin,
                                              double ray_tmax) const override {
    std::optional<hit_record> closest{};
    auto closest_so_far = ray_tmax;

    for (const auto &object : objects) {
      if (auto rec = object->hit(r, ray_tmin, closest_so_far)) {
        closest_so_far = rec->t;
        closest = rec;
      }
    }

    return closest;
  }
};

#endif
