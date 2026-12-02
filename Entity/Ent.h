#pragma once

#include <unordered_map>

#include "Core/Identifiable.h"
#include "Core/Updatable.h"
#include "Transform.h"
#include "Utils/Json.h"
#include "Core/Id.h"

class Ent final : public Identifiable<Ent>, public Updatable {
public:
  Transform mTransform;

  Ent() = default;
  Ent(const Json& json);

  Ent* parent();
  void setParent(Ent* parent);

private:
  Ent* mParent = nullptr;
  std::unordered_map<Id<Ent>, Ent*> mChildren;

  void update() override;
};
