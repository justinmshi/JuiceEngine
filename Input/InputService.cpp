#include "InputService.h"
#include "WindowsInputHandler.h"
#include "Core/arithmetics.h"
#include "InputKeyCode.h"

bool InputService::getKey(InputKeyCode keyCode) const {
  return mDown.contains(keyCode) && !mDirty.contains(keyCode) || !mDown.contains(keyCode) && mDirty.contains(keyCode);
}

bool InputService::getKeyDown(InputKeyCode keyCode) const {
  return !mDown.contains(keyCode) && mDirty.contains(keyCode);
}

bool InputService::getKeyUp(InputKeyCode keyCode) const {
  return mDown.contains(keyCode) && mDirty.contains(keyCode);
}

void InputService::init() {
#ifdef _WIN32
  mHandler = std::make_unique<WindowsInputHandler>();
#endif
}

void InputService::update() {
  for (u8 i = 0; i < static_cast<u8>(InputKeyCode::COUNT); i++) {
    InputKeyCode keyCode = static_cast<InputKeyCode>(i);

    if (mDirty.contains(keyCode)) {
      if (mDown.contains(keyCode))
        mDown.erase(keyCode);
      else
        mDown.insert(keyCode);
      mDirty.erase(keyCode);
    }

    if (!mHandler)
      continue;

    bool key = mHandler->getKey(keyCode);
    if (key && !mDown.contains(keyCode) || !key && mDown.contains(keyCode))
      mDirty.insert(keyCode);
  }
}
