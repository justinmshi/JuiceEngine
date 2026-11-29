#pragma once

#include <string>
#include <memory>

#include "Core/Singleton.h"
#include "Scene.h"

DEFINE_SINGLETON(SceneManager)
public:
  Scene* scene() const;
  void loadScene(std::string sceneName);

private:
  std::unique_ptr<Scene> mScene;

  void init() override;
  END_DEFINE_SINGLETON
