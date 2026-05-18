#pragma once

#include <chrono>

#include <Magnum/GL/Mesh.h>
#include <Magnum/Math/Vector2.h>
#include <Magnum/Shaders/PhongGL.h>

#include "AssetLoader.h"

class SceneRenderer {
public:
    void resize(const Magnum::Vector2i& framebufferSize);
    void draw();
    void orbit(const Magnum::Vector2& relativePosition);
    void zoom(float delta);

private:
    Magnum::Matrix4 viewMatrix() const;

    Magnum::Vector2i _framebufferSize{0};
    Magnum::GL::Mesh _bodyMesh{Magnum::NoCreate};
    Magnum::Shaders::PhongGL _shader;
    Magnum::Shaders::PhongGL _texturedShader{Magnum::Shaders::PhongGL::Configuration{}
        .setFlags(Magnum::Shaders::PhongGL::Flag::DiffuseTexture)};
    AssetLoader _assetLoader;
    bool _attemptedCarLoad = false;
    std::chrono::steady_clock::time_point _lastFrameTime{};
    float _spinAngle = 0.0f;
    float _yaw = 18.0f;
    float _pitch = 10.0f;
    float _distance = 7.8f;
};
