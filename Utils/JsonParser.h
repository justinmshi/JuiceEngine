#pragma once

#include <string>
#include <fstream>

#include "Json.h"

class JsonParser final {
public:
  static Json parse(std::string filename);

  JsonParser() = delete;

private:
  static Json parse(std::ifstream& file);
  static f64 parseNum(std::ifstream& file);
  static std::string parseStr(std::ifstream& file);
  static bool parseBool(std::ifstream& file);
  static JsonArray parseArr(std::ifstream& file);
  static JsonObject parseObj(std::ifstream& file);
  static std::nullptr_t parseNull(std::ifstream& file);
};
