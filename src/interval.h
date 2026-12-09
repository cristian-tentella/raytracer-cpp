#ifndef INTERVAL_H
#define INTERVAL_H

#include "utility.h"

struct interval {
  double min{+infinity};
  double max{-infinity};

  [[nodiscard]] constexpr double size() const noexcept { return max - min; }

  [[nodiscard]] constexpr bool contains(double x) const noexcept {
    return min <= x && x <= max;
  }
  [[nodiscard]] constexpr bool surrounds(double x) const noexcept {
    return min < x && x < max;
  }

  [[nodiscard]] static constexpr interval empty() noexcept {
    return {+infinity, -infinity};
  }

  [[nodiscard]] static constexpr interval universe() noexcept {
    return {-infinity, +infinity};
  }
};

#endif
