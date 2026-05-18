#include "App.h"

#include <Magnum/GL/DefaultFramebuffer.h>
#include <Magnum/GL/Renderer.h>

using namespace Magnum;

App::App(const Arguments& arguments): Platform::Application{
    arguments,
    Configuration{}
        .setTitle("Magnum Car Demo")
        .setSize({1280, 720})
} {
    GL::Renderer::enable(GL::Renderer::Feature::DepthTest);
    GL::Renderer::enable(GL::Renderer::Feature::FaceCulling);

    const Vector2i window = windowSize();
    const Vector2i framebuffer = framebufferSize();
    _scene.resize(framebuffer);
    _hud.setup(window, framebuffer);
}

void App::drawEvent() {
    _scene.draw();
    _hud.draw();

    swapBuffers();
    redraw();
}

void App::viewportEvent(ViewportEvent& event) {
    GL::defaultFramebuffer.setViewport({{}, event.framebufferSize()});
    _scene.resize(event.framebufferSize());
    _hud.resize(event.windowSize(), event.framebufferSize());
}

void App::pointerPressEvent(PointerEvent& event) {
    if(event.pointer() == Pointer::MouseLeft) {
        _rotating = true;
        event.setAccepted();
    }
}

void App::pointerReleaseEvent(PointerEvent& event) {
    if(event.pointer() == Pointer::MouseLeft) {
        _rotating = false;
        event.setAccepted();
    }
}

void App::pointerMoveEvent(PointerMoveEvent& event) {
    if(_rotating) {
        _scene.orbit(event.relativePosition());
        event.setAccepted();
    }
}

void App::scrollEvent(ScrollEvent& event) {
    _scene.zoom(event.offset().y());
    event.setAccepted();
}
