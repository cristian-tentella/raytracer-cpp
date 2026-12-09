#ifndef UTILITY_H
#define UTILITY_H

#include <limits>
#include <numbers>

// Constants

inline constexpr double infinity = std::numeric_limits<double>::infinity();

// Utility Functions

inline double degrees_to_radians(double degrees) {
  return degrees * std::numbers::pi / 180.0;
}

#endif
