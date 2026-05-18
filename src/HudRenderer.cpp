#include "HudRenderer.h"

#ifdef MAGNUM_CAR_DEMO_ENABLE_IMGUI
#include <imgui.h>
#include <Magnum/GL/Renderer.h>
#include <Magnum/ImGuiIntegration/Context.h>
#endif

using namespace Magnum;

#ifdef MAGNUM_CAR_DEMO_ENABLE_IMGUI
namespace {
void CenterTextLineY(float extraOffset = 0.0f) {
    const float lineHeight = ImGui::GetTextLineHeight();
    const float contentHeight = ImGui::GetContentRegionAvail().y;
    const float y = ImGui::GetCursorPosY() + Math::max((contentHeight - lineHeight)*0.5f + extraOffset, 0.0f);
    ImGui::SetCursorPosY(y);
}
}
#endif

HudRenderer::~HudRenderer() = default;

void HudRenderer::setup(const Vector2i& windowSize, const Vector2i& framebufferSize) {
    _windowSize = windowSize;
    _framebufferSize = framebufferSize;

#ifdef MAGNUM_CAR_DEMO_ENABLE_IMGUI
    _context = std::make_unique<ImGuiIntegration::Context>(
        Vector2{windowSize}, windowSize, framebufferSize);
    ImGui::StyleColorsDark();
    ImGui::GetIO().FontGlobalScale = 1.35f;
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(1.25f);
    style.WindowRounding = 16.0f;
    style.FrameRounding = 10.0f;
    style.WindowBorderSize = 1.4f;
    style.WindowPadding = ImVec2{20.0f, 16.0f};
    style.ItemSpacing = ImVec2{12.0f, 12.0f};
    style.Colors[ImGuiCol_WindowBg] = ImVec4{0.05f, 0.08f, 0.11f, 0.76f};
    style.Colors[ImGuiCol_Border] = ImVec4{0.23f, 0.76f, 0.91f, 0.45f};
    style.Colors[ImGuiCol_Text] = ImVec4{0.92f, 0.97f, 1.0f, 1.0f};
    style.Colors[ImGuiCol_Separator] = ImVec4{0.23f, 0.76f, 0.91f, 0.45f};
#endif
}

void HudRenderer::resize(const Vector2i& windowSize, const Vector2i& framebufferSize) {
    _windowSize = windowSize;
    _framebufferSize = framebufferSize;

#ifdef MAGNUM_CAR_DEMO_ENABLE_IMGUI
    if(_context) _context->relayout(Vector2{windowSize}, windowSize, framebufferSize);
#endif
}

void HudRenderer::draw() {
#ifdef MAGNUM_CAR_DEMO_ENABLE_IMGUI
    if(!_context) return;

    GL::Renderer::setBlendEquation(GL::Renderer::BlendEquation::Add,
        GL::Renderer::BlendEquation::Add);
    GL::Renderer::setBlendFunction(GL::Renderer::BlendFunction::SourceAlpha,
        GL::Renderer::BlendFunction::OneMinusSourceAlpha);

    _context->newFrame();

    ImGuiWindowFlags chrome = ImGuiWindowFlags_NoCollapse|
        ImGuiWindowFlags_NoBringToFrontOnFocus|
        ImGuiWindowFlags_NoInputs|
        ImGuiWindowFlags_NoMove|
        ImGuiWindowFlags_NoResize|
        ImGuiWindowFlags_NoSavedSettings|
        ImGuiWindowFlags_NoTitleBar;

    ImGui::SetNextWindowPos(ImVec2{24.0f, 24.0f});
    ImGui::SetNextWindowSize(ImVec2{_windowSize.x() - 48.0f, 104.0f});
    ImGui::Begin("TopBar", nullptr, chrome);
    ImGui::SetWindowFontScale(1.0f);
    CenterTextLineY(-4.0f);
    ImGui::TextColored(ImVec4{0.45f, 0.95f, 0.78f, 1.0f}, "READY");
    ImGui::SameLine();
    ImGui::SetCursorPosX((_windowSize.x() - 280.0f)*0.5f);
    ImGui::TextColored(ImVec4{0.86f, 0.93f, 1.0f, 1.0f}, "E-MOTO");
    ImGui::SameLine();
    ImGui::SetCursorPosX(_windowSize.x() - 310.0f);
    ImGui::TextColored(ImVec4{0.48f, 0.83f, 1.0f, 1.0f}, "126 km");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2{(_windowSize.x() - 700.0f)*0.5f, _windowSize.y() - 178.0f});
    ImGui::SetNextWindowSize(ImVec2{700.0f, 148.0f});
    ImGui::Begin("BottomBar", nullptr, chrome);
    ImGui::SetWindowFontScale(0.9f);
    ImGui::TextColored(ImVec4{0.48f, 0.83f, 1.0f, 1.0f}, "SPEED");
    ImGui::SetWindowFontScale(2.15f);
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() - 4.0f);
    ImGui::TextUnformatted("088 km/h");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::End();

    GL::Renderer::enable(GL::Renderer::Feature::Blending);
    GL::Renderer::enable(GL::Renderer::Feature::ScissorTest);
    GL::Renderer::disable(GL::Renderer::Feature::DepthTest);
    GL::Renderer::disable(GL::Renderer::Feature::FaceCulling);
    _context->drawFrame();
    GL::Renderer::enable(GL::Renderer::Feature::DepthTest);
    GL::Renderer::enable(GL::Renderer::Feature::FaceCulling);
    GL::Renderer::disable(GL::Renderer::Feature::ScissorTest);
    GL::Renderer::disable(GL::Renderer::Feature::Blending);
#endif
}
