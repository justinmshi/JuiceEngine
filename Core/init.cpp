#include "AppState.h"
#include "Scene/SceneManager.h"
#include "Input/InputService.h"
#include "Debug/DebugService.h"
#include "FrameHandler.h"

void init() {
  AppState::initInstance();
  SceneManager::initInstance();
  InputService::initInstance();
  DebugService::initInstance();
  FrameHandler::initInstance();
}
