#include <print>
#include <format>

#include "DebugService.h"
#include "Input/InputService.h"
#include "Input/InputKeyCode.h"
#include "Entity/Ent.h"
//#include "Scene/SceneManager.h"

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

  //if (inputService->getKeyDown(InputKeyCode::S)) {
  //  SceneManager* sceneManager = SceneManager::instance();
  //  for (auto& [id, ent] : sceneManager->scene()->mEnts) {
  //    std::println("Ent Id = {} Parent Id = {}", static_cast<u64>(id), ent->parent() ? static_cast<u64>(ent->parent()->id()) : -1);
  //    for (u8 i = 0; i < 4; i++) {
  //      for (u8 j = 0; j < 4; j++)
  //        std::print("{}, ", ent->mTransform.mMat.at(i, j));

  //      std::println();
  //    }
  //  }
  //}
}
