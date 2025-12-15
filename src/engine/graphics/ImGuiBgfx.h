#pragma once

#include <imgui.h>
#include <bgfx/bgfx.h>

namespace Engine {

// ImGui renderer backend for bgfx
class ImGuiBgfx {
public:
    static void Init();
    static void Shutdown();
    static void NewFrame();
    static void RenderDrawData(ImDrawData* drawData);

private:
    static bgfx::VertexLayout s_VertexLayout;
    static bgfx::TextureHandle s_FontTexture;
    static bgfx::UniformHandle s_TextureUniform;
    static bgfx::ProgramHandle s_Program;
    static bool s_Initialized;
};

} // namespace Engine
