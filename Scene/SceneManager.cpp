#include <memory>
#include <format>

#include "SceneManager.h"
#include "Utils/Json.h"
#include "Utils/JsonParser.h"

Scene* SceneManager::scene() const {
  return mScene.get();
}

void SceneManager::loadScene(std::string sceneName) {
  Json json = JsonParser::parse(std::format("Resources/{}.jescene", sceneName));
  mScene = std::make_unique<Scene>(json);
}

void SceneManager::init() {
#ifndef INITIAL_SCENE
  loadScene("Default");
#else
  loadScene(INITIAL_SCENE);
#endif
}
