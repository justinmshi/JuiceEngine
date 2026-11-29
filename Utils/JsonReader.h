#pragma once

#include <string>

#include "Json.h"

class JsonReader final {
public:
  static Json read(std::string filename);

  JsonReader() = delete;
};
