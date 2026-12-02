#pragma once

#include <variant>
#include <string>
#include <cstddef>
#include <vector>
#include <unordered_map>

#include "Core/arithmetics.h"

struct JsonArray;
struct JsonObject;

using Json = std::variant<
  f64,
  std::string,
  bool,
  JsonArray,
  JsonObject,
  std::nullptr_t
>;

struct JsonArray final : public std::vector<Json> {};

struct JsonObject final : public std::unordered_map<std::string, Json> {};
