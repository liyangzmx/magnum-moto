#pragma once

#include <Magnum/Math/Vector2.h>
#include <memory>

#ifdef MAGNUM_CAR_DEMO_ENABLE_IMGUI
#include <Magnum/ImGuiIntegration/Context.h>
#endif

class HudRenderer {
public:
    ~HudRenderer();

    void setup(const Magnum::Vector2i& windowSize, const Magnum::Vector2i& framebufferSize);
    void resize(const Magnum::Vector2i& windowSize, const Magnum::Vector2i& framebufferSize);
    void draw();

private:
    Magnum::Vector2i _windowSize{0};
    Magnum::Vector2i _framebufferSize{0};
#ifdef MAGNUM_CAR_DEMO_ENABLE_IMGUI
    std::unique_ptr<Magnum::ImGuiIntegration::Context> _context;
#endif
};
