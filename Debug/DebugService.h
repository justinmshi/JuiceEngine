#pragma once

#include <string>

#include "Core/Service.h"

DEFINE_SERVICE(Debug)
public:
  void log(std::string msg) const;

private:
  bool mIsEnabled = false;

  void update() override;
  END_DEFINE_SERVICE
