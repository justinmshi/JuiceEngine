#pragma once

#include "Utils/Json.h"
#include "Math/Mat.h"

class Transform final {
public:
  Transform() = default;
  Transform(const Json& json);

  Mat4x4 mMat = Mat4x4::identity();
};
