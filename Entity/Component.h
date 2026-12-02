#pragma once

#include "Core/Updatable.h"

class Component : public Updatable {
protected:
  Component() = default;

private:
  virtual void update() override {}
};
