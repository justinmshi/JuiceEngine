#pragma once

#include "Core/arithmetics.h"

#define DEFINE_INPUT_HANDLER(name) class name##InputHandler final: public InputHandler {\
private:\
  bool getKey(InputKeyCode keyCode) const override;\
};

class InputService;
enum class InputKeyCode: u8;

class InputHandler {
  friend InputService;

private:
  virtual bool getKey(InputKeyCode keyCode) const = 0;
};
