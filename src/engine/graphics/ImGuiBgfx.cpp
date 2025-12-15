#include "ImGuiBgfx.h"
#include "engine/core/Logger.h"

#include <bgfx/bgfx.h>
#include <bgfx/embedded_shader.h>
#include <bx/math.h>

// Include the pre-compiled shader binaries from bgfx examples
#include "vs_ocornut_imgui.bin.h"
#include "fs_ocornut_imgui.bin.h"

namespace Engine {

static const bgfx::EmbeddedShader s_embeddedShaders[] = {
    BGFX_EMBEDDED_SHADER(vs_ocornut_imgui),
    BGFX_EMBEDDED_SHADER(fs_ocornut_imgui),
    BGFX_EMBEDDED_SHADER_END()
};

bgfx::VertexLayout ImGuiBgfx::s_VertexLayout;
bgfx::TextureHandle ImGuiBgfx::s_FontTexture = BGFX_INVALID_HANDLE;
bgfx::UniformHandle ImGuiBgfx::s_TextureUniform = BGFX_INVALID_HANDLE;
bgfx::ProgramHandle ImGuiBgfx::s_Program = BGFX_INVALID_HANDLE;
bool ImGuiBgfx::s_Initialized = false;

void ImGuiBgfx::Init()
{
    if (s_Initialized) return;

    // Create vertex layout for ImGui
    // ImDrawVert layout: float pos[2], float uv[2], uint32 col
    s_VertexLayout
        .begin()
        .add(bgfx::Attrib::Position, 2, bgfx::AttribType::Float)
        .add(bgfx::Attrib::TexCoord0, 2, bgfx::AttribType::Float)
        .add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true)
        .end();

    // Create texture uniform
    s_TextureUniform = bgfx::createUniform("s_tex", bgfx::UniformType::Sampler);

    // Create shaders using embedded shader system
    bgfx::RendererType::Enum type = bgfx::getRendererType();
    LOG_INFO("Creating ImGui shaders for renderer type: {}", bgfx::getRendererName(type));
    
    bgfx::ShaderHandle vs = bgfx::createEmbeddedShader(s_embeddedShaders, type, "vs_ocornut_imgui");
    bgfx::ShaderHandle fs = bgfx::createEmbeddedShader(s_embeddedShaders, type, "fs_ocornut_imgui");
    
    if (!bgfx::isValid(vs)) {
        LOG_ERROR("Failed to create ImGui vertex shader!");
        return;
    }
    if (!bgfx::isValid(fs)) {
        LOG_ERROR("Failed to create ImGui fragment shader!");
        return;
    }
    
    s_Program = bgfx::createProgram(vs, fs, true);

    if (!bgfx::isValid(s_Program)) {
        LOG_ERROR("Failed to create ImGui shader program!");
        return;
    }
    
    LOG_INFO("ImGui shader program created successfully, handle={}", s_Program.idx);

    // Create font texture
    ImGuiIO& io = ImGui::GetIO();
    unsigned char* pixels;
    int width, height;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);

    s_FontTexture = bgfx::createTexture2D(
        (uint16_t)width,
        (uint16_t)height,
        false,
        1,
        bgfx::TextureFormat::RGBA8,
        0,
        bgfx::copy(pixels, width * height * 4)
    );

    if (!bgfx::isValid(s_FontTexture)) {
        LOG_ERROR("Failed to create ImGui font texture!");
        return;
    }
    
    LOG_INFO("ImGui font texture created: {}x{}, handle={}", width, height, s_FontTexture.idx);

    io.Fonts->SetTexID((ImTextureID)(intptr_t)s_FontTexture.idx);

    s_Initialized = true;
    LOG_INFO("ImGui bgfx backend initialized");
}

void ImGuiBgfx::Shutdown()
{
    if (!s_Initialized) return;

    if (bgfx::isValid(s_Program)) {
        bgfx::destroy(s_Program);
        s_Program = BGFX_INVALID_HANDLE;
    }
    if (bgfx::isValid(s_FontTexture)) {
        bgfx::destroy(s_FontTexture);
        s_FontTexture = BGFX_INVALID_HANDLE;
    }
    if (bgfx::isValid(s_TextureUniform)) {
        bgfx::destroy(s_TextureUniform);
        s_TextureUniform = BGFX_INVALID_HANDLE;
    }

    s_Initialized = false;
}

void ImGuiBgfx::NewFrame()
{
    // Nothing needed here for bgfx
}

void ImGuiBgfx::RenderDrawData(ImDrawData* drawData)
{
    if (!s_Initialized || !bgfx::isValid(s_Program)) {
        LOG_ERROR("ImGui bgfx not initialized or invalid program");
        return;
    }

    // Avoid rendering when minimized
    int fbWidth = (int)(drawData->DisplaySize.x * drawData->FramebufferScale.x);
    int fbHeight = (int)(drawData->DisplaySize.y * drawData->FramebufferScale.y);
    if (fbWidth <= 0 || fbHeight <= 0) {
        return;
    }

    // Check if there's anything to render
    if (drawData->CmdListsCount == 0) {
        return;
    }
    
    static int frameCount = 0;
    if (frameCount++ % 300 == 0) {  // Log every ~5 seconds at 60fps
        LOG_INFO("ImGui rendering {} command lists, {} total vertices, DisplaySize=({}, {}), FbScale=({}, {})", 
                 drawData->CmdListsCount, drawData->TotalVtxCount,
                 drawData->DisplaySize.x, drawData->DisplaySize.y,
                 drawData->FramebufferScale.x, drawData->FramebufferScale.y);
    }

    bgfx::ViewId viewId = 200;  // Use view 200 for ImGui (renders after view 0)
    bgfx::setViewName(viewId, "ImGui");
    bgfx::setViewMode(viewId, bgfx::ViewMode::Sequential);

    const bgfx::Caps* caps = bgfx::getCaps();

    // Setup orthographic projection (matching official bgfx imgui implementation)
    // left=x, right=x+width, bottom=y+height, top=y (y-axis flipped for screen coords)
    float ortho[16];
    float x = drawData->DisplayPos.x;
    float y = drawData->DisplayPos.y;
    float width = drawData->DisplaySize.x;
    float height = drawData->DisplaySize.y;

    bx::mtxOrtho(ortho, x, x + width, y + height, y, 0.0f, 1000.0f, 0.0f, caps->homogeneousDepth);
    bgfx::setViewTransform(viewId, nullptr, ortho);
    bgfx::setViewRect(viewId, 0, 0, (uint16_t)width, (uint16_t)height);
    
    // Touch view to ensure it's included in the frame
    bgfx::touch(viewId);

    ImVec2 clipOff = drawData->DisplayPos;
    ImVec2 clipScale = drawData->FramebufferScale;

    // Render command lists
    for (int n = 0; n < drawData->CmdListsCount; n++) {
        const ImDrawList* cmdList = drawData->CmdLists[n];
        
        uint32_t numVertices = (uint32_t)cmdList->VtxBuffer.Size;
        uint32_t numIndices = (uint32_t)cmdList->IdxBuffer.Size;

        if (!bgfx::getAvailTransientVertexBuffer(numVertices, s_VertexLayout) ||
            !bgfx::getAvailTransientIndexBuffer(numIndices, sizeof(ImDrawIdx) == 4)) {
            break;
        }

        bgfx::TransientVertexBuffer tvb;
        bgfx::TransientIndexBuffer tib;
        bgfx::allocTransientVertexBuffer(&tvb, numVertices, s_VertexLayout);
        bgfx::allocTransientIndexBuffer(&tib, numIndices, sizeof(ImDrawIdx) == 4);

        // Copy vertex data
        ImDrawVert* vertices = (ImDrawVert*)tvb.data;
        bx::memCopy(vertices, cmdList->VtxBuffer.Data, numVertices * sizeof(ImDrawVert));

        // Copy index data
        ImDrawIdx* indices = (ImDrawIdx*)tib.data;
        bx::memCopy(indices, cmdList->IdxBuffer.Data, numIndices * sizeof(ImDrawIdx));

        for (int cmd_i = 0; cmd_i < cmdList->CmdBuffer.Size; cmd_i++) {
            const ImDrawCmd* cmd = &cmdList->CmdBuffer[cmd_i];

            if (cmd->UserCallback) {
                cmd->UserCallback(cmdList, cmd);
            } else if (cmd->ElemCount > 0) {
                // Clip rect - project into framebuffer space
                ImVec4 clipRect;
                clipRect.x = (cmd->ClipRect.x - clipOff.x) * clipScale.x;
                clipRect.y = (cmd->ClipRect.y - clipOff.y) * clipScale.y;
                clipRect.z = (cmd->ClipRect.z - clipOff.x) * clipScale.x;
                clipRect.w = (cmd->ClipRect.w - clipOff.y) * clipScale.y;

                if (clipRect.x < fbWidth && clipRect.y < fbHeight && 
                    clipRect.z >= 0.0f && clipRect.w >= 0.0f) {
                    
                    const uint16_t xx = (uint16_t)(clipRect.x > 0.0f ? clipRect.x : 0.0f);
                    const uint16_t yy = (uint16_t)(clipRect.y > 0.0f ? clipRect.y : 0.0f);
                    bgfx::setScissor(xx, yy,
                        (uint16_t)(clipRect.z - xx),
                        (uint16_t)(clipRect.w - yy)
                    );

                    uint64_t state = 0
                        | BGFX_STATE_WRITE_RGB
                        | BGFX_STATE_WRITE_A
                        | BGFX_STATE_BLEND_FUNC(BGFX_STATE_BLEND_SRC_ALPHA, BGFX_STATE_BLEND_INV_SRC_ALPHA)
                        | BGFX_STATE_MSAA;

                    bgfx::TextureHandle texture = { (uint16_t)(intptr_t)cmd->GetTexID() };
                    
                    static int drawCount = 0;
                    if (drawCount++ % 300 == 0) {
                        LOG_INFO("ImGui draw: texId={}, vtxOff={}, idxOff={}, elemCount={}, clip=({},{},{},{})",
                            texture.idx, cmd->VtxOffset, cmd->IdxOffset, cmd->ElemCount,
                            xx, yy, (uint16_t)(clipRect.z - xx), (uint16_t)(clipRect.w - yy));
                    }
                    
                    bgfx::setTexture(0, s_TextureUniform, texture);
                    bgfx::setVertexBuffer(0, &tvb, cmd->VtxOffset, numVertices);
                    bgfx::setIndexBuffer(&tib, cmd->IdxOffset, cmd->ElemCount);
                    bgfx::setState(state);
                    bgfx::submit(viewId, s_Program);
                }
            }
        }
    }
}

} // namespace Engine
