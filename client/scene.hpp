#pragma once
#include "runtime.hpp"
#include <memory>

namespace sky
{
  // Limits of the .scene format, also honoured by scenes composed in memory.
  inline constexpr uint32_t maxSceneMeshes = 65536, maxSceneInstances = 524288;
  inline constexpr float sceneExtent = 1e7f; // magnitude of any coordinate or basis component

  Scene loadScene(const Path& path);

  // The collision index is built from the scene beside it: replace both together
  // on a map change.
  struct Level
  {
    std::string name;
    Scene scene;
    Collision collision;
    Level(const Path& data, const std::string& key);
    Level(Scene source, std::string key);
  };
}
