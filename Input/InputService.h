#pragma once

#include <memory>
#include <unordered_set>

#include "Core/arithmetics.h"
#include "Core/Service.h"
#include "InputHandler.h"

enum class InputKeyCode: u8;

DEFINE_SERVICE(Input)
public:
  bool getKey(InputKeyCode keyCode) const;
  bool getKeyDown(InputKeyCode keyCode) const;
  bool getKeyUp(InputKeyCode keyCode) const;

private:
  std::unique_ptr<InputHandler> mHandler;
  std::unordered_set<InputKeyCode> mDown;
  std::unordered_set<InputKeyCode> mDirty;

  void init() override;
  void update() override;
  END_DEFINE_SERVICE
