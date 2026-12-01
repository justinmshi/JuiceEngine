#pragma once

#include <concepts>
#include <string>
#include <format>
#include <cmath>
#include <array>

#include "Core/arithmetics.h"
#include "Core/exceptions.h"

template<typename T, u8 N>
  requires (std::signed_integral<T> || std::floating_point<T>) && (N > 1)
struct Vec final {
public:
  Vec() = default;

  template<typename... Els>
    requires (... && std::convertible_to<Els, T>) && (sizeof...(Els) <= N)
  Vec(Els... els) {
    u8 i = 0;
    (..., (at(i++) = els));
  }

  T& x() {
    return at(0);
  }

  T& y() {
    return at(1);
  }

  T& z() requires (N > 2) {
    return at(2);
  }

  T& w() requires (N > 3) {
    return at(3);
  }

  T& at(u8 i) {
    return mEls[i];
  }

  T at(u8 i) const {
    return mEls[i];
  }

  Vec operator-() const {
    return -1 * *this;
  }

  Vec operator+(const Vec& other) const {
    Vec result;
    for (u8 i = 0; i < N; i++)
      result.at(i) = at(i) + other.at(i);
    return result;
  }

  Vec operator-(const Vec& other) const {
    return *this + -other;
  }

  Vec operator*(T constant) const {
    Vec result;
    for (u8 i = 0; i < N; i++)
      result.at(i) = at(i) * constant;
    return result;
  }

  Vec operator/(T constant) const {
    return *this * (1 / constant);
  }

  operator std::string() const {
    std::string result = std::format("[{}] = {}", 0, at(0));
    for (u8 i = 1; i < N; i++)
      result += std::format(", [{}] = {}", i, at(i));
    return result;
  }

  f64 dot(const Vec& other) const {
    f64 result = 0;
    for (u8 i = 0; i < N; i++)
      result += at(i) * other.at(i);
    return result;
  }

  Vec<T, 3> cross(const Vec<T, 3>& other) const {
    return Vec<T, 3>(
      y() * other.z() - z() * other.y(),
      z() * other.x() - x() * other.z(),
      x() * other.y() - y() * other.x()
    );
  }

  Vec<T, 7> cross(const Vec<T, 7>& other) const {
    throw NotImplementedException();
  }

  f64 lengthSq() const {
    return this->dot(*this);
  }

  f64 length() const {
    return std::sqrt(lengthSq());
  }

  Vec unit() const {
    return *this / length();
  }

private:
  std::array<T, N> mEls {};
};

template<typename T, u8 N>
Vec<T, N> operator*(T constant, const Vec<T, N>& vec) {
  return vec * constant;
}
