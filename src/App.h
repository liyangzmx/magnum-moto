#pragma once

#include <Magnum/Platform/Sdl2Application.h>

#include "HudRenderer.h"
#include "SceneRenderer.h"

class App final: public Magnum::Platform::Application {
public:
    explicit App(const Arguments& arguments);

private:
    void drawEvent() override;
    void viewportEvent(ViewportEvent& event) override;
    void pointerPressEvent(PointerEvent& event) override;
    void pointerReleaseEvent(PointerEvent& event) override;
    void pointerMoveEvent(PointerMoveEvent& event) override;
    void scrollEvent(ScrollEvent& event) override;

    SceneRenderer _scene;
    HudRenderer _hud;
    bool _rotating = false;
};
