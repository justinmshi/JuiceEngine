#include <variant>
#include <unordered_map>

#include "Scene.h"
#include "Utils/Json.h"
#include "Core/arithmetics.h"
#include "Entity/Ent.h"

Scene::Scene(const Json& json) {
  const JsonObject* obj = std::get_if<JsonObject>(&json);
  if (!obj)
    return;
  if (obj->contains("ents")) {
    const Json& entsJson = obj->at("ents");
    const JsonArray* entsArr = std::get_if<JsonArray>(&entsJson);
    if (entsArr) {
      std::unordered_map<f64, Ent*> ents;
      std::unordered_map<f64, f64> parents;
      for (const Json& entJson : *entsArr) {
        const JsonObject* entObj = std::get_if<JsonObject>(&entJson);
        if (!entObj || !entObj->contains("id"))
          continue;
        const Json& idJson = entObj->at("id");
        const f64* idNum = std::get_if<f64>(&idJson);
        if (!idNum)
          continue;
        Ent* ent = new Ent(entJson);
        mEnts[ent->id()] = std::unique_ptr<Ent>(ent);
        ents[*idNum] = ent;
        if (entObj->contains("parent")) {
          const Json& parentJson = entObj->at("parent");
          const f64* parentNum = std::get_if<f64>(&parentJson);
          if (!parentNum)
            continue;
          parents[*idNum] = *parentNum;
        }
      }
      for (const auto& [idNum, parentNum] : parents) {
        ents[idNum]->setParent(ents[parentNum]);
      }
    }
  }
}

const std::unordered_map<Id<Ent>, std::unique_ptr<Ent>>& Scene::ents() {
  return mEnts;
}
