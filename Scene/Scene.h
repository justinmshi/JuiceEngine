#pragma once

#include <unordered_map>
#include <memory>

#include "Utils/Json.h"
#include "Core/Id.h"
#include "Entity/Ent.h"

class Scene final {
public:
  Scene() = default;
  Scene(const Json& json);

  const std::unordered_map<Id<Ent>, std::unique_ptr<Ent>>& ents();

private:
  std::unordered_map<Id<Ent>, std::unique_ptr<Ent>> mEnts;
};
