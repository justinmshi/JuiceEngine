#include <variant>

#include "Transform.h"
#include "Utils/Json.h"
#include "Math/Mat.h"

Transform::Transform(const Json& json) {
  const JsonObject* obj = std::get_if<JsonObject>(&json);
  if (!obj)
    return;
  if (obj->contains("mat")) {
    const Json& matJson = obj->at("mat");
    mMat = Mat4x4(matJson);
  }
}
