#ifndef IMGUI_RAYLIB_H
#define IMGUI_RAYLIB_H

// Dear ImGui platform + renderer backend on top of raylib/rlgl.
// Only compiled into Debug and Development builds.
#ifdef TLD_DEV_TOOLS

void ImGuiRaylibSetup();
void ImGuiRaylibShutdown();

// Call between BeginDrawing/EndDrawing: Begin before any ImGui calls, End to render.
void ImGuiRaylibBegin();
void ImGuiRaylibEnd();

#endif

#endif
