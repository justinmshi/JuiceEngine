#include <print>
#include <format>

#include "DebugService.h"
#include "Input/InputService.h"
#include "Input/InputKeyCode.h"
#include "Entity/Ent.h"
#include "Scene/SceneManager.h"

void DebugService::log(std::string msg) const {
  std::println("{}", msg);
}

void DebugService::update() {
  InputService* inputService = InputService::instance();
  if (!inputService)
    return;

  if (inputService->getKeyDown(InputKeyCode::BACKTICK)) {
    mIsEnabled = !mIsEnabled;
    log(std::format("Debug service {}", mIsEnabled ? "enabled" : "disabled"));
  }

  if (!mIsEnabled)
    return;

  if (inputService->getKeyDown(InputKeyCode::E)) {
    Ent ent;
    log(std::format("Ent Id = {}", ent.id()));
  }

  if (inputService->getKeyDown(InputKeyCode::S)) {
    SceneManager* sceneManager = SceneManager::instance();
    if (sceneManager)
      for (const auto& [id, ent] : sceneManager->scene()->ents()) {
        log(std::format("Ent Id = {}", ent->id()));
        if (ent->parent())
          log(std::format("Parent Id = {}", ent->parent()->id()));
        log(ent->mTransform.mMat);
      }
  }
}
