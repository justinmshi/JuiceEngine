#pragma once

#include "Math/Mat.h"

class Transform final {
public:
  Mat4x4 mMat = Mat4x4::identity();
};
