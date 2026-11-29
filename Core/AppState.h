#pragma once

#include "Singleton.h"

DEFINE_SINGLETON(AppState)
public:
  bool mShouldRun = true;
  END_DEFINE_SINGLETON
