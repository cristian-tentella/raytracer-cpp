#ifndef VEC3_H
#define VEC3_H

#include "utility.h"
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>

struct vec3 {
  std::array<double, 3> components{};

  constexpr double x() const noexcept { return components[0]; }
  constexpr double y() const noexcept { return components[1]; }
  constexpr double z() const noexcept { return components[2]; }

  constexpr bool operator==(const vec3&) const = default;

  constexpr double operator[](std::size_t i) const {
    assert(i < 3);
    return components[i];
  }

  constexpr double& operator[](std::size_t i) {
    assert(i < 3);
    return components[i];
  }

  constexpr vec3 operator-() const noexcept {
    return vec3{-components[0], -components[1], -components[2]};
  }

  constexpr vec3& operator+=(const vec3& other) noexcept {
    components[0] += other.components[0];
    components[1] += other.components[1];
    components[2] += other.components[2];
    return *this;
  }

  constexpr vec3& operator-=(const vec3& other) noexcept {
    components[0] -= other.components[0];
    components[1] -= other.components[1];
    components[2] -= other.components[2];
    return *this;
  }

  constexpr vec3& operator*=(const double s) noexcept {
    components[0] *= s;
    components[1] *= s;
    components[2] *= s;
    return *this;
  }

  constexpr vec3& operator/=(const double s) noexcept {
    components[0] /= s;
    components[1] /= s;
    components[2] /= s;
    return *this;
  }

  [[nodiscard]] double length() const noexcept {
    return std::sqrt(length_squared());
  }

  [[nodiscard]] constexpr double length_squared() const noexcept {
    return components[0] * components[0] + components[1] * components[1] +
           components[2] * components[2];
  }

  [[nodiscard]] constexpr bool near_zero() const {
    auto s = 1e-8;
    return (std::fabs(components[0]) < s) && (std::fabs(components[1]) < s) &&
           (std::fabs(components[2]) < s);
  }

  [[nodiscard]] static vec3 random() {
    return vec3{random_double(), random_double(), random_double()};
  }

  [[nodiscard]] static vec3 random(double min, double max) {
    return vec3{random_double(min, max), random_double(min, max),
                random_double(min, max)};
  }
};

using point3 = vec3;

constexpr vec3 operator+(vec3 lhs, const vec3& rhs) noexcept {
  lhs += rhs;
  return lhs;
}

constexpr vec3 operator-(vec3 lhs, const vec3& rhs) noexcept {
  lhs -= rhs;
  return lhs;
}

constexpr vec3 operator*(vec3 lhs, const double rhs) noexcept {
  lhs *= rhs;
  return lhs;
}

constexpr vec3 operator*(double lhs, const vec3& rhs) noexcept {
  return rhs * lhs;
}

constexpr vec3 operator*(const vec3& u, const vec3& v) noexcept {
  return vec3{
      u.components[0] * v.components[0],
      u.components[1] * v.components[1],
      u.components[2] * v.components[2],
  };
}

constexpr vec3 operator/(vec3 lhs, const double rhs) noexcept {
  lhs /= rhs;
  return lhs;
}

[[nodiscard]] constexpr double dot(const vec3& u, const vec3& v) noexcept {
  return u.x() * v.x() + u.y() * v.y() + u.z() * v.z();
}

[[nodiscard]] constexpr vec3 cross(const vec3& u, const vec3& v) noexcept {
  return vec3{u.y() * v.z() - u.z() * v.y(), u.z() * v.x() - u.x() * v.z(),
              u.x() * v.y() - u.y() * v.x()};
}

[[nodiscard]] inline vec3 unit_vector(const vec3& v) noexcept {
  assert(v.length_squared() > 0);
  return v / v.length();
}

[[nodiscard]] inline vec3 random_unit_vector() {
  while (true) {
    auto v = vec3::random(-1, 1);
    auto length_squared = v.length_squared();

    if (1e-160 < length_squared && length_squared <= 1) {
      return v / std::sqrt(length_squared);
    }
  }
}

[[nodiscard]] inline vec3 random_unit_vector_on_hemisphere(const vec3& normal) {
  vec3 on_unit_sphere = random_unit_vector();
  if (dot(on_unit_sphere, normal) > 0.0) {
    return on_unit_sphere;
  }
  return -on_unit_sphere;
}

[[nodiscard]] inline vec3 reflect(const vec3& v, const vec3& n) {
  return v - 2 * dot(v, n) * n;
}

#endif
