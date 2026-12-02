#pragma once

#include "Math/Mat.h"
#include "Utils/Json.h"

class Transform final {
public:
  Mat4x4 mMat = Mat4x4::identity();

  Transform() = default;
  Transform(const Json& json);
};
