#ifndef UTILITY_H
#define UTILITY_H

#include <limits>
#include <numbers>
#include <random>

// Constants

inline constexpr double infinity = std::numeric_limits<double>::infinity();

// Utility Functions

constexpr inline double degrees_to_radians(double degrees) noexcept {
  return degrees * std::numbers::pi / 180.0;
}

[[nodiscard]] inline double random_double() {
  thread_local std::mt19937 engine{42};
  thread_local std::uniform_real_distribution<double> dist{0.0, 1.0};
  return dist(engine);
}

[[nodiscard]] inline double random_double(double min, double max) {
  return min + (max - min) * random_double();
}

#endif
