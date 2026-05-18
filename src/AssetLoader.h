#pragma once

#include <optional>
#include <string>
#include <vector>

#include <Magnum/GL/Mesh.h>
#include <Magnum/GL/Texture.h>
#include <Magnum/Math/Color.h>
#include <Magnum/Math/Matrix4.h>

struct LoadResult {
    bool ok;
    std::string message;
};

struct LoadedCarMaterial {
    Magnum::Color4 baseColor{1.0f};
    std::optional<std::size_t> diffuseTextureIndex;
};

struct LoadedCarInstance {
    std::size_t meshIndex;
    Magnum::Matrix4 transform;
    std::optional<std::size_t> materialIndex;
};

struct LoadedCarMesh {
    std::vector<Magnum::GL::Mesh> meshes;
    std::vector<Magnum::GL::Texture2D> textures;
    std::vector<LoadedCarMaterial> materials;
    std::vector<LoadedCarInstance> instances;
};

class AssetLoader {
public:
    LoadResult loadCar(const std::string& path);

    std::optional<LoadedCarMesh>& car() { return _car; }
    const std::optional<LoadedCarMesh>& car() const { return _car; }

private:
    std::optional<LoadedCarMesh> _car;
};
