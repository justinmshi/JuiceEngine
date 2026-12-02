#pragma once

#include <concepts>
#include <functional>
#include <format>

#include "arithmetics.h"

template<typename T>
struct Id final {
public:
  Id() {
    static u64 counter = 0;
    mVal = counter++;
  }

  template<typename U>
    requires std::convertible_to<U, u64>
  Id(U val) : mVal(val) {}

  bool operator==(const Id& other) const = default;

  operator u64() const {
    return mVal;
  }

private:
  u64 mVal;
};

template<typename T>
struct std::hash<Id<T>> {
public:
  std::size_t operator()(Id<T> id) const {
    std::hash<u64> hash;
    return hash(id);
  }
};

template<typename T>
struct std::formatter<Id<T>> {
public:
  constexpr std::format_parse_context::iterator parse(std::format_parse_context& ctx) {
    return ctx.begin();
  }

  std::format_context::iterator format(Id<T> id, std::format_context& ctx) const {
    return std::format_to(ctx.out(), "{}", static_cast<u64>(id));
  }
};
