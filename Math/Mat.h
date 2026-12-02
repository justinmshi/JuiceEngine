#pragma once

#include <concepts>
#include <variant>
#include <string>
#include <format>
#include <array>

#include "Core/arithmetics.h"
#include "Utils/Json.h"
#include "Vec.h"

template<typename T, u8 M, u8 N>
  requires (std::signed_integral<T> || std::floating_point<T>) && (M > 1 && N > 1)
struct Mat final {
public:
  static const Mat& identity() requires (M == N) {
    static Mat identity = []() {
      Mat result;
      for (u8 i = 0; i < M; i++)
        result.at(i, i) = 1;
      return result;
      }();
    return identity;
  }

  Mat() = default;

  Mat(const Json& json) {
    const JsonArray* arr = std::get_if<JsonArray>(&json);
    if (!arr || arr->size() > M * N)
      return;
    for (u8 i = 0; i < arr->size(); i++) {
      const f64* elNum = std::get_if<f64>(&arr->at(i));
      if (!elNum)
        continue;
      at(i) = *elNum;
    }
  }

  template<typename... Els>
    requires (... && std::convertible_to<Els, T>) && (sizeof...(Els) <= M * N)
  Mat(Els... els) {
    u8 i = 0;
    (..., (at(i++) = els));
  }

  T& at(u8 i) {
    return mEls[i];
  }

  T at(u8 i) const {
    return mEls[i];
  }

  T& at(u8 i, u8 j) {
    return mEls[i * N + j];
  }

  T at(u8 i, u8 j) const {
    return mEls[i * N + j];
  }

  Mat operator-() const {
    return -1 * *this;
  }

  Mat operator+(const Mat& other) const {
    Mat result;
    for (u8 i = 0; i < M * N; i++)
      result.at(i) = at(i) + other.at(i);
    return result;
  }

  Mat operator-(const Mat& other) const {
    return *this + -other;
  }

  Mat operator*(T constant) const {
    Mat result;
    for (u8 i = 0; i < M * N; i++)
      result.at(i) = at(i) + constant;
    return result;
  }

  Mat operator/(T constant) const {
    return *this * (1 / constant);
  }

  template<u8 P>
  Mat<T, M, P> operator*(const Mat<T, N, P>& other) const {
    Mat<T, M, P> result;
    for (u8 i = 0; i < M; i++)
      for (u8 j = 0; j < P; j++)
        for (u8 k = 0; k < N; k++)
          result.at(i, j) += at(i, k) * other.at(k, j);
    return result;
  }

  operator std::string() const {
    std::string result = std::format("[{}, {}] = {}", 0, 0, at(0, 0));
    for (int j = 1; j < N; j++)
      result += std::format(", [{}, {}] = {}", 0, j, at(0, j));
    for (int i = 1; i < M; i++) {
      result += std::format(",\n[{}, {}] = {}", i, 0, at(i, 0));
      for (int j = 1; j < N; j++)
        result += std::format(", [{}, {}] = {}", i, j, at(i, j));
    }
    return result;
  }

  Mat<T, N, M> transpose() const {
    Mat<T, N, M> result;
    for (u8 i = 0; i < N; i++)
      for (u8 j = 0; j < M; j++)
        result.at(i, j) = at(j, i);
    return result;
  }

  Vec<T, N> row(u8 i) const {
    Vec<T, N> result;
    for (u8 j = 0; j < N; j++)
      result.at(j) = at(i, j);
    return result;
  }

  Vec<T, M> col(u8 j) const {
    Vec<T, M> result;
    for (u8 i = 0; i < M; i++)
      result.at(i) = at(i, j);
    return result;
  }

private:
  std::array<T, M* N> mEls{};
};

template<typename T, u8 M, u8 N>
Mat<T, M, N> operator*(T constant, const Mat<T, M, N> mat) {
  return mat * constant;
}

using Mat4x4 = Mat<f64, 4, 4>;
