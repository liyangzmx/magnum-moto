#include "AssetLoader.h"

#include <Corrade/Containers/Optional.h>
#include <Corrade/Containers/Pointer.h>
#include <Corrade/PluginManager/Manager.h>
#include <Magnum/ImageView.h>
#include <Magnum/GL/Texture.h>
#include <Magnum/GL/TextureFormat.h>
#include <Magnum/MeshTools/Compile.h>
#include <Magnum/SceneTools/Hierarchy.h>
#include <Magnum/Trade/AbstractImporter.h>
#include <Magnum/Trade/ImageData.h>
#include <Magnum/Trade/MaterialData.h>
#include <Magnum/Trade/MeshData.h>
#include <Magnum/Trade/SceneData.h>
#include <Magnum/Trade/TextureData.h>

using namespace Magnum;

LoadResult AssetLoader::loadCar(const std::string& path) {
    PluginManager::Manager<Trade::AbstractImporter> manager;

    Containers::Pointer<Trade::AbstractImporter> importer =
        manager.loadAndInstantiate("AnySceneImporter");
    if(!importer)
        return {false, "Failed to instantiate AnySceneImporter"};

    if(!importer->openFile(path))
        return {false, "Failed to open car asset: " + path};

    if(importer->meshCount() == 0)
        return {false, "Car asset contains no meshes: " + path};

    LoadedCarMesh car;
    car.meshes.reserve(importer->meshCount());
    car.textures.reserve(importer->textureCount());
    car.materials.reserve(importer->materialCount());

    for(UnsignedInt i = 0; i != importer->meshCount(); ++i) {
        Containers::Optional<Trade::MeshData> meshData = importer->mesh(i);
        if(!meshData)
            return {false, "Failed to read mesh " + std::to_string(i) + " from: " + path};

        GL::Mesh compiled = MeshTools::compile(*meshData, MeshTools::CompileFlag::GenerateFlatNormals);
        if(compiled.id() == 0)
            return {false, "Failed to compile mesh " + std::to_string(i) + " from: " + path};

        car.meshes.push_back(std::move(compiled));
    }

    if(car.meshes.empty())
        return {false, "No drawable meshes compiled from: " + path};

    for(UnsignedInt i = 0; i != importer->textureCount(); ++i) {
        Containers::Optional<Trade::TextureData> textureData = importer->texture(i);
        if(!textureData)
            return {false, "Failed to read texture " + std::to_string(i) + " from: " + path};

        if(textureData->type() != Trade::TextureType::Texture2D)
            return {false, "Unsupported non-2D texture " + std::to_string(i) + " in: " + path};

        Containers::Optional<Trade::ImageData2D> imageData = importer->image2D(textureData->image());
        if(!imageData)
            return {false, "Failed to read texture image " + std::to_string(textureData->image()) + " from: " + path};

        GL::Texture2D texture;
        texture
            .setMagnificationFilter(textureData->magnificationFilter())
            .setMinificationFilter(textureData->minificationFilter(), textureData->mipmapFilter())
            .setWrapping(textureData->wrapping().xy())
            .setStorage(1, GL::textureFormat(imageData->format()), imageData->size())
            .setSubImage(0, {}, ImageView2D{
                imageData->storage(),
                imageData->format(),
                imageData->size(),
                imageData->data()
            })
            .generateMipmap();
        car.textures.push_back(std::move(texture));
    }

    for(UnsignedInt i = 0; i != importer->materialCount(); ++i) {
        Containers::Optional<Trade::MaterialData> materialData = importer->material(i);
        if(!materialData)
            return {false, "Failed to read material " + std::to_string(i) + " from: " + path};

        LoadedCarMaterial material;
        if(materialData->hasAttribute(Trade::MaterialAttribute::BaseColor))
            material.baseColor = materialData->attribute<Color4>(Trade::MaterialAttribute::BaseColor);
        else if(materialData->hasAttribute(Trade::MaterialAttribute::DiffuseColor))
            material.baseColor = materialData->attribute<Color4>(Trade::MaterialAttribute::DiffuseColor);

        if(materialData->hasAttribute(Trade::MaterialAttribute::BaseColorTexture))
            material.diffuseTextureIndex = materialData->attribute<UnsignedInt>(Trade::MaterialAttribute::BaseColorTexture);
        else if(materialData->hasAttribute(Trade::MaterialAttribute::DiffuseTexture))
            material.diffuseTextureIndex = materialData->attribute<UnsignedInt>(Trade::MaterialAttribute::DiffuseTexture);

        car.materials.push_back(std::move(material));
    }

    if(importer->sceneCount() > 0 && importer->defaultScene() != -1) {
        Containers::Optional<Trade::SceneData> scene = importer->scene(importer->defaultScene());
        if(scene && scene->is3D() && scene->hasField(Trade::SceneField::Mesh)) {
            Containers::Array<Containers::Pair<UnsignedInt, Containers::Pair<UnsignedInt, Int>>> meshesMaterials =
                scene->meshesMaterialsAsArray();
            Containers::Array<Matrix4> transformations =
                SceneTools::absoluteFieldTransformations3D(*scene, Trade::SceneField::Mesh);

            car.instances.reserve(meshesMaterials.size());
            for(std::size_t i = 0; i != meshesMaterials.size(); ++i) {
                const Int materialId = meshesMaterials[i].second().second();
                car.instances.push_back({
                    meshesMaterials[i].second().first(),
                    transformations[i],
                    materialId >= 0 ? std::optional<std::size_t>{std::size_t(materialId)} : std::nullopt
                });
            }
        }
    }

    if(car.instances.empty()) {
        car.instances.reserve(car.meshes.size());
        for(std::size_t i = 0; i != car.meshes.size(); ++i)
            car.instances.push_back({i, Matrix4{}, std::nullopt});
    }

    _car = std::move(car);
    return {true, "Loaded " + std::to_string(_car->meshes.size()) + " car meshes and " +
        std::to_string(_car->instances.size()) + " car instances from " + path};
}
