#pragma once

#include "Singleton.h"

class Updatable;

DEFINE_SINGLETON(FrameHandler)
public:
  void frame() const;

private:
  void update(Updatable* updatable) const;
  END_DEFINE_SINGLETON
