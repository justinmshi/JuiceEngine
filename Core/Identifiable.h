#pragma once

#include "Id.h"

template<typename T>
class Identifiable {
  friend T;

public:
  Id<T> id() const {
    return mId;
  }

private:
  Id<T> mId;

  Identifiable() = default;
};
