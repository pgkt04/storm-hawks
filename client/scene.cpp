#include "scene.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <string_view>

namespace sky
{
  namespace
  {
    constexpr std::string_view sceneHeader = "SKYSCN01";
    constexpr uint64_t maxFileSize = 512u << 20;
    constexpr uint32_t maxVertices = 1000000, maxIndices = 3000000, maxTextureKey = 255;

    enum MeshFlags : uint32_t
    {
      meshAdditive = 1,
      meshSolid = 2,
      meshKnownFlags = meshAdditive | meshSolid
    };

    // Vertices, indices and instances are stored exactly as they lie in memory.
    static_assert(sizeof(Vertex) == 32 && sizeof(Transform) == 48 && sizeof(Instance) == 52);

    void require(bool ok, const char* what)
    {
      if (!ok)
        throw std::runtime_error(what);
    }

    class Reader
    {
      std::ifstream m_file;
      uint64_t m_remaining;

    public:
      explicit Reader(const Path& path) : m_file(path, std::ios::binary), m_remaining(std::filesystem::file_size(path))
      {
        require(m_file && m_remaining <= maxFileSize, "Missing or oversized scene");
      }

      void bytes(void* out, size_t size)
      {
        require(size <= m_remaining && m_file.read(static_cast<char*>(out), size), "Truncated scene");
        m_remaining -= size;
      }

      template <class T> void array(std::vector<T>& out)
      {
        bytes(out.data(), out.size() * sizeof(T));
      }

      uint32_t number()
      {
        uint32_t n;
        bytes(&n, sizeof(n));
        return n;
      }

      uint32_t count(uint32_t limit)
      {
        const auto n = number();
        require(n > 0 && n <= limit, "Invalid scene count");
        return n;
      }

      // A relative path below the texture directory, or empty for plain colour.
      std::string texture()
      {
        const auto size = number();
        if (size == 0)
          return {};
        require(size <= maxTextureKey, "Texture key size");
        std::string key(size, '\0');
        bytes(key.data(), size);
        constexpr std::string_view forbidden(":\\\0", 3);
        require(
          key.ends_with(".dds") && key[0] != '/' && key.find("..") == key.npos && key.find_first_of(forbidden) == key.npos,
          "Invalid texture key"
        );
        return key;
      }

      void finish() const
      {
        require(m_remaining == 0, "Trailing scene data");
      }
    };

    // Also rejects NaN, which fails every comparison.
    bool valid(Vec3 v)
    {
      return std::abs(v.x) < sceneExtent && std::abs(v.y) < sceneExtent && std::abs(v.z) < sceneExtent;
    }

    bool valid(const Vertex& v)
    {
      return valid(v.position) && valid(v.normal) && std::isfinite(v.u) && std::isfinite(v.v);
    }

    bool valid(const Transform& t)
    {
      return valid(t.x) && valid(t.y) && valid(t.z) && valid(t.position);
    }

    void read_mesh(Reader& file, Mesh& mesh)
    {
      mesh.texture = file.texture();
      mesh.color = file.number();
      const auto flags = file.number();
      require((flags & ~meshKnownFlags) == 0, "Unknown mesh flags");
      mesh.additive = (flags & meshAdditive) != 0;
      mesh.solid = (flags & meshSolid) != 0;

      mesh.vertices.resize(file.count(maxVertices));
      mesh.indices.resize(file.count(maxIndices));
      file.array(mesh.vertices);
      file.array(mesh.indices);
      for (const Vertex& v : mesh.vertices)
        require(valid(v), "Invalid vertex");
      require(mesh.indices.size() % 3 == 0 && std::ranges::max(mesh.indices) < mesh.vertices.size(), "Invalid triangle");
    }
  }

  Scene loadScene(const Path& path)
  {
    Reader file(path);
    char header[sceneHeader.size()];
    file.bytes(header, sizeof(header));
    require(std::string_view(header, sizeof(header)) == sceneHeader, "Unknown scene format");

    Scene scene;
    scene.meshes.resize(file.count(maxSceneMeshes));
    scene.instances.resize(file.count(maxSceneInstances));
    for (Mesh& mesh : scene.meshes)
      read_mesh(file, mesh);
    file.array(scene.instances);
    for (const Instance& i : scene.instances)
      require(i.mesh < scene.meshes.size() && valid(i.world), "Invalid placement");
    file.finish();
    return scene;
  }

  Level::Level(const Path& data, const std::string& key) : Level(loadScene(data / (key + ".scene")), key)
  {
  }

  Level::Level(Scene source, std::string key) : name(std::move(key)), scene(std::move(source)), collision(scene)
  {
  }
}
