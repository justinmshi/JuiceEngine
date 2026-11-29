#include "FrameHandler.h"
#include "Input/InputService.h"
#include "Debug/DebugService.h"
#include "Updatable.h"

void FrameHandler::frame() const {
  update(InputService::instance());
  update(DebugService::instance());
}

void FrameHandler::update(Updatable* updatable) const {
  if (!updatable || !updatable->mIsActive)
    return;

  updatable->update();
}
