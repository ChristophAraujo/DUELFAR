#include "ImGuiRaylib.h"

#ifdef TLD_DEV_TOOLS

#include <imgui.h>
#include <raylib.h>
#include <rlgl.h>

#include <cfloat>
#include <cstdint>

static Texture2D fontTexture = {};

struct KeyMapping
{
    int raylibKey;
    ImGuiKey imguiKey;
};

static const KeyMapping KEY_MAP[] = {
    { KEY_TAB, ImGuiKey_Tab }, { KEY_LEFT, ImGuiKey_LeftArrow }, { KEY_RIGHT, ImGuiKey_RightArrow },
    { KEY_UP, ImGuiKey_UpArrow }, { KEY_DOWN, ImGuiKey_DownArrow }, { KEY_PAGE_UP, ImGuiKey_PageUp },
    { KEY_PAGE_DOWN, ImGuiKey_PageDown }, { KEY_HOME, ImGuiKey_Home }, { KEY_END, ImGuiKey_End },
    { KEY_INSERT, ImGuiKey_Insert }, { KEY_DELETE, ImGuiKey_Delete }, { KEY_BACKSPACE, ImGuiKey_Backspace },
    { KEY_SPACE, ImGuiKey_Space }, { KEY_ENTER, ImGuiKey_Enter }, { KEY_ESCAPE, ImGuiKey_Escape },
    { KEY_KP_ENTER, ImGuiKey_KeypadEnter },
    { KEY_LEFT_CONTROL, ImGuiKey_LeftCtrl }, { KEY_RIGHT_CONTROL, ImGuiKey_RightCtrl },
    { KEY_LEFT_SHIFT, ImGuiKey_LeftShift }, { KEY_RIGHT_SHIFT, ImGuiKey_RightShift },
    { KEY_LEFT_ALT, ImGuiKey_LeftAlt }, { KEY_RIGHT_ALT, ImGuiKey_RightAlt },
    { KEY_LEFT_SUPER, ImGuiKey_LeftSuper }, { KEY_RIGHT_SUPER, ImGuiKey_RightSuper },
    { KEY_APOSTROPHE, ImGuiKey_Apostrophe }, { KEY_COMMA, ImGuiKey_Comma }, { KEY_MINUS, ImGuiKey_Minus },
    { KEY_PERIOD, ImGuiKey_Period }, { KEY_SLASH, ImGuiKey_Slash }, { KEY_SEMICOLON, ImGuiKey_Semicolon },
    { KEY_EQUAL, ImGuiKey_Equal }, { KEY_LEFT_BRACKET, ImGuiKey_LeftBracket }, { KEY_BACKSLASH, ImGuiKey_Backslash },
    { KEY_RIGHT_BRACKET, ImGuiKey_RightBracket }, { KEY_GRAVE, ImGuiKey_GraveAccent },
};

static void UpdateInput(ImGuiIO& io)
{
    for (const KeyMapping& mapping : KEY_MAP)
        io.AddKeyEvent(mapping.imguiKey, IsKeyDown(mapping.raylibKey));
    for (int i = 0; i < 26; i++)
        io.AddKeyEvent((ImGuiKey)(ImGuiKey_A + i), IsKeyDown(KEY_A + i));
    for (int i = 0; i < 10; i++)
        io.AddKeyEvent((ImGuiKey)(ImGuiKey_0 + i), IsKeyDown(KEY_ZERO + i));
    for (int i = 0; i < 12; i++)
        io.AddKeyEvent((ImGuiKey)(ImGuiKey_F1 + i), IsKeyDown(KEY_F1 + i));

    io.AddKeyEvent(ImGuiMod_Ctrl, IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL));
    io.AddKeyEvent(ImGuiMod_Shift, IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT));
    io.AddKeyEvent(ImGuiMod_Alt, IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT));
    io.AddKeyEvent(ImGuiMod_Super, IsKeyDown(KEY_LEFT_SUPER) || IsKeyDown(KEY_RIGHT_SUPER));

    // Characters are only consumed when ImGui wants text, so gameplay keeps its char queue.
    if (io.WantTextInput)
    {
        for (int c = GetCharPressed(); c != 0; c = GetCharPressed())
            io.AddInputCharacter((unsigned int)c);
    }

    if (IsCursorHidden())
    {
        io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
    }
    else
    {
        Vector2 mouse = GetMousePosition();
        io.AddMousePosEvent(mouse.x, mouse.y);
    }
    io.AddMouseButtonEvent(0, IsMouseButtonDown(MOUSE_BUTTON_LEFT));
    io.AddMouseButtonEvent(1, IsMouseButtonDown(MOUSE_BUTTON_RIGHT));
    io.AddMouseButtonEvent(2, IsMouseButtonDown(MOUSE_BUTTON_MIDDLE));
    Vector2 wheel = GetMouseWheelMoveV();
    io.AddMouseWheelEvent(wheel.x, wheel.y);
}

static void RenderDrawData(ImDrawData* drawData)
{
    rlDrawRenderBatchActive();
    rlDisableBackfaceCulling();

    for (int listIndex = 0; listIndex < drawData->CmdListsCount; listIndex++)
    {
        const ImDrawList* list = drawData->CmdLists[listIndex];
        const ImDrawVert* vertices = list->VtxBuffer.Data;
        const ImDrawIdx* indices = list->IdxBuffer.Data;

        for (const ImDrawCmd& cmd : list->CmdBuffer)
        {
            if (cmd.UserCallback)
            {
                cmd.UserCallback(list, &cmd);
                continue;
            }

            int clipX = (int)(cmd.ClipRect.x - drawData->DisplayPos.x);
            int clipY = (int)(cmd.ClipRect.y - drawData->DisplayPos.y);
            int clipW = (int)(cmd.ClipRect.z - cmd.ClipRect.x);
            int clipH = (int)(cmd.ClipRect.w - cmd.ClipRect.y);
            if (clipW <= 0 || clipH <= 0)
                continue;

            rlEnableScissorTest();
            rlScissor(clipX, GetScreenHeight() - (clipY + clipH), clipW, clipH);

            unsigned int textureId = (unsigned int)(intptr_t)cmd.GetTexID();
            rlBegin(RL_TRIANGLES);
            rlSetTexture(textureId);
            for (unsigned int i = 0; i + 2 < cmd.ElemCount; i += 3)
            {
                // rlgl flushes when the batch is full; the triangle state must then be restarted.
                if (rlCheckRenderBatchLimit(3))
                {
                    rlBegin(RL_TRIANGLES);
                    rlSetTexture(textureId);
                }
                for (unsigned int k = 0; k < 3; k++)
                {
                    const ImDrawVert& v = vertices[cmd.VtxOffset + indices[cmd.IdxOffset + i + k]];
                    rlColor4ub((unsigned char)(v.col >> 0), (unsigned char)(v.col >> 8),
                               (unsigned char)(v.col >> 16), (unsigned char)(v.col >> 24));
                    rlTexCoord2f(v.uv.x, v.uv.y);
                    rlVertex2f(v.pos.x, v.pos.y);
                }
            }
            rlEnd();
            rlDrawRenderBatchActive();
        }
    }

    rlSetTexture(0);
    rlDisableScissorTest();
    rlEnableBackfaceCulling();
}

void ImGuiRaylibSetup()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.BackendPlatformName = "imgui_impl_raylib";
    io.BackendRendererName = "imgui_impl_rlgl";
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui::StyleColorsDark();

    unsigned char* pixels = nullptr;
    int width = 0;
    int height = 0;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);
    Image image = { pixels, width, height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
    fontTexture = LoadTextureFromImage(image);
    io.Fonts->SetTexID((ImTextureID)(intptr_t)fontTexture.id);
}

void ImGuiRaylibShutdown()
{
    ImGui::GetIO().Fonts->SetTexID(0);
    UnloadTexture(fontTexture);
    fontTexture = {};
    ImGui::DestroyContext();
}

void ImGuiRaylibBegin()
{
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2((float)GetScreenWidth(), (float)GetScreenHeight());
    float deltaTime = GetFrameTime();
    io.DeltaTime = deltaTime > 0.0f ? deltaTime : 1.0f / 60.0f;
    UpdateInput(io);
    ImGui::NewFrame();
}

void ImGuiRaylibEnd()
{
    ImGui::Render();
    RenderDrawData(ImGui::GetDrawData());
}

#endif
