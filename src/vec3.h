#ifndef VEC3_H
#define VEC3_H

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

  constexpr double &operator[](std::size_t i) {
    assert(i < 3);
    return components[i];
  }

  constexpr vec3 operator-() const noexcept {
    return vec3{-components[0], -components[1], -components[2]};
  }

  constexpr vec3 &operator+=(const vec3 &other) noexcept {
    components[0] += other.components[0];
    components[1] += other.components[1];
    components[2] += other.components[2];
    return *this;
  }

  constexpr vec3 &operator-=(const vec3 &other) noexcept {
    components[0] -= other.components[0];
    components[1] -= other.components[1];
    components[2] -= other.components[2];
    return *this;
  }

  constexpr vec3 &operator*=(const double s) noexcept {
    components[0] *= s;
    components[1] *= s;
    components[2] *= s;
    return *this;
  }

  constexpr vec3 &operator/=(const double s) noexcept {
    components[0] /= s;
    components[1] /= s;
    components[2] /= s;
    return *this;
  }

  [[nodiscard]] double length() const noexcept { return std::sqrt(length_squared()); }

  [[nodiscard]] constexpr double length_squared() const noexcept {
    return components[0] * components[0] + components[1] * components[1] +
           components[2] * components[2];
  }
};

using point3 = vec3;

constexpr vec3 operator+(vec3 lhs, const vec3 &rhs) noexcept {
  lhs += rhs;
  return lhs;
}

constexpr vec3 operator-(vec3 lhs, const vec3 &rhs) noexcept {
  lhs -= rhs;
  return lhs;
}

constexpr vec3 operator*(vec3 lhs, const double rhs) noexcept {
  lhs *= rhs;
  return lhs;
}

constexpr vec3 operator*(double lhs, const vec3 &rhs) noexcept {
  return rhs * lhs;
}

constexpr vec3 operator/(vec3 lhs, const double rhs) noexcept {
  lhs /= rhs;
  return lhs;
}

[[nodiscard]] constexpr double dot(const vec3 &u, const vec3 &v) noexcept {
  return u.x() * v.x() + u.y() * v.y() + u.z() * v.z();
}

[[nodiscard]] constexpr vec3 cross(const vec3 &u, const vec3 &v) noexcept {
  return vec3{u.y() * v.z() - u.z() * v.y(), u.z() * v.x() - u.x() * v.z(),
              u.x() * v.y() - u.y() * v.x()};
}

[[nodiscard]] inline vec3 unit_vector(const vec3 &v) noexcept {
  assert(v.length_squared() > 0);
  return v / v.length();
}

#endif
