#include "SceneRenderer.h"

#include <Magnum/GL/DefaultFramebuffer.h>
#include <Magnum/GL/Renderer.h>
#include <Magnum/Math/Color.h>
#include <Magnum/Math/Matrix4.h>
#include <Magnum/Math/Vector3.h>
#include <Magnum/MeshTools/Compile.h>
#include <Magnum/Primitives/Cube.h>
#include <Magnum/Trade/MeshData.h>

using namespace Magnum;
using namespace Math::Literals;

namespace {
Matrix4 projectionFor(const Vector2i& framebufferSize) {
    const Float aspect = framebufferSize.y() > 0 ?
        Float(framebufferSize.x())/Float(framebufferSize.y()) : 16.0f/9.0f;

    return Matrix4::perspectiveProjection(Deg{35.0f}, aspect, 0.01f, 100.0f);
}

}

Matrix4 SceneRenderer::viewMatrix() const {
    const Rad yaw = Deg{_yaw};
    const Rad pitch = Deg{_pitch};
    const Vector3 eye{
        _distance*std::cos(Float(pitch))*std::sin(Float(yaw)),
        _distance*std::sin(Float(pitch)),
        _distance*std::cos(Float(pitch))*std::cos(Float(yaw))
    };

    return Matrix4::lookAt(
        eye,
        Vector3{0.0f, -0.15f, 0.0f},
        Vector3::yAxis()
    ).invertedRigid();
}

void SceneRenderer::resize(const Vector2i& framebufferSize) {
    _framebufferSize = framebufferSize;
    GL::defaultFramebuffer.setViewport({{}, framebufferSize});
}

void SceneRenderer::orbit(const Vector2& relativePosition) {
    _yaw -= relativePosition.x()*0.35f;
    _pitch -= relativePosition.y()*0.25f;
    _pitch = Math::clamp(_pitch, -75.0f, 75.0f);
}

void SceneRenderer::zoom(float delta) {
    _distance = Math::clamp(_distance - delta*0.35f, 4.2f, 16.0f);
}

void SceneRenderer::draw() {
    const auto now = std::chrono::steady_clock::now();
    if(_lastFrameTime.time_since_epoch().count() != 0) {
        const std::chrono::duration<float> elapsed = now - _lastFrameTime;
        _spinAngle += elapsed.count()*18.0f;
        if(_spinAngle > 360.0f) _spinAngle -= 360.0f;
    }
    _lastFrameTime = now;

    GL::Renderer::setClearColor(Color4{0.06f, 0.09f, 0.13f, 1.0f});
    GL::defaultFramebuffer.clear(GL::FramebufferClear::Color|GL::FramebufferClear::Depth);

    if(_bodyMesh.id() == 0) {
        _bodyMesh = MeshTools::compile(Primitives::cubeSolid());

        _shader
            .setAmbientColor(0x2e3642_rgbf)
            .setDiffuseColor(0xf06d72_rgbf)
            .setSpecularColor(0xffffff_rgbf)
            .setShininess(64.0f);

        _texturedShader
            .setAmbientColor(0x2e3642_rgbf)
            .setDiffuseColor(0xffffff_rgbf)
            .setSpecularColor(0xffffff_rgbf)
            .setShininess(64.0f);
    }

    if(!_attemptedCarLoad) {
        _attemptedCarLoad = true;
        _assetLoader.loadCar("assets/emoto/motorcycle.glb");
    }

    const Matrix4 projection = projectionFor(_framebufferSize);
    const Matrix4 view = this->viewMatrix();
    const Vector4 lightPosition = view*Vector4{3.5f, 4.0f, 6.0f, 0.0f};

    const Matrix4 bodyTransform =
        Matrix4::translation({0.0f, 0.0f, 0.0f})*
        Matrix4::rotationY(Deg{180.0f + _spinAngle})*
        Matrix4::scaling(Vector3{3.0f});

    const Matrix4 bodyCameraTransform = view*bodyTransform;

    if(_assetLoader.car()) {
        for(const LoadedCarInstance& instance: _assetLoader.car()->instances) {
            GL::Mesh& mesh = _assetLoader.car()->meshes[instance.meshIndex];
            const Matrix4 instanceCameraTransform = bodyCameraTransform*instance.transform;
            const LoadedCarMaterial* material = nullptr;
            if(instance.materialIndex && *instance.materialIndex < _assetLoader.car()->materials.size())
                material = &_assetLoader.car()->materials[*instance.materialIndex];

            if(material && material->diffuseTextureIndex &&
               *material->diffuseTextureIndex < _assetLoader.car()->textures.size()) {
                _texturedShader
                    .bindDiffuseTexture(_assetLoader.car()->textures[*material->diffuseTextureIndex])
                    .setDiffuseColor(material->baseColor)
                    .setTransformationMatrix(instanceCameraTransform)
                    .setNormalMatrix(instanceCameraTransform.normalMatrix())
                    .setProjectionMatrix(projection)
                    .setLightPositions({lightPosition})
                    .draw(mesh);
            } else {
                _shader
                    .setDiffuseColor(material ? material->baseColor.rgb() : 0xf06d72_rgbf)
                    .setTransformationMatrix(instanceCameraTransform)
                    .setNormalMatrix(instanceCameraTransform.normalMatrix())
                    .setProjectionMatrix(projection)
                    .setLightPositions({lightPosition})
                    .draw(mesh);
            }
        }
    } else {
        _shader
            .setDiffuseColor(0xf06d72_rgbf)
            .setTransformationMatrix(bodyCameraTransform)
            .setNormalMatrix(bodyCameraTransform.normalMatrix())
            .setProjectionMatrix(projection)
            .setLightPositions({lightPosition})
            .draw(_bodyMesh);
    }
}
