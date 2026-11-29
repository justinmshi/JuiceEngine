#include "Ent.h"

Ent::Ent(Json json) {
  // TODO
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
