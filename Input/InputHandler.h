#pragma once

#include "Core/arithmetics.h"

#define DEFINE_INPUT_HANDLER(name) \
  class name##InputHandler final: public InputHandler {\
  public:\
    bool getKey(InputKeyCode keyCode) const override;\
  };

enum class InputKeyCode : u8;

class InputHandler {
public:
  virtual bool getKey(InputKeyCode keyCode) const = 0;
};
