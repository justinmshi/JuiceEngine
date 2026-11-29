#include <format>
#include <memory>

#include "SceneManager.h"
#include "Utils/Json.h"
#include "Utils/JsonReader.h"

Scene* SceneManager::scene() const {
  return mScene.get();
}

void SceneManager::loadScene(std::string sceneName) {
  Json json = JsonReader::read(std::format("Resources/{}.jescene", sceneName));
  mScene = std::make_unique<Scene>(json);
}

void SceneManager::init() {
#ifndef INITIAL_SCENE
  loadScene("Default");
#else
  loadScene(INITIAL_SCENE);
#endif
}
