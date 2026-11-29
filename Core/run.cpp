#include "AppState.h"
#include "FrameHandler.h"

void run() {
  AppState* appState = AppState::instance();
  FrameHandler* frameHandler = FrameHandler::instance();

  if (!appState || !frameHandler)
    return;

  while (appState->mShouldRun)
    frameHandler->frame();
}
