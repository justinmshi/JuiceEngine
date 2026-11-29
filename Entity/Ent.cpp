#include <variant>

#include "Ent.h"
#include "Utils/Json.h"
#include "Transform.h"

Ent::Ent(const Json& json) {
  const JsonObject* obj = std::get_if<JsonObject>(&json);
  if (!obj)
    return;
  if (obj->contains("transform")) {
    const Json& transformJson = obj->at("transform");
    mTransform = Transform(transformJson);
  }
}

Ent* Ent::parent() {
  return mParent;
}

void Ent::setParent(Ent* parent) {
  if (mParent) {
    mParent->mChildren.erase(mId);
  }

  parent->mChildren[mId] = this;
  mParent = parent;
}

void Ent::update() {}
