#include "App.h"
#include "BuildConfig.h"
#include "Scene.h"
#include "MainMenuScene.h"
#include "Physics/PhysicsWorld.h"

#include <raylib.h>
#include <rlgl.h>

#include <cstdarg>
#include <cstdio>
#include <cstdlib>

#ifdef TLD_DEV_TOOLS
#include "UI/ImGuiRaylib.h"
#include <imgui.h>
#endif

static FILE* logFile = nullptr;

static void LogCallback(int level, const char* text, va_list args)
{
    const char* prefix = "INFO";
    switch (level)
    {
    case LOG_TRACE: prefix = "TRACE"; break;
    case LOG_DEBUG: prefix = "DEBUG"; break;
    case LOG_WARNING: prefix = "WARNING"; break;
    case LOG_ERROR: prefix = "ERROR"; break;
    case LOG_FATAL: prefix = "FATAL"; break;
    default: break;
    }

    char message[2048];
    vsnprintf(message, sizeof(message), text, args);
    printf("%s: %s\n", prefix, message);
    if (logFile)
    {
        fprintf(logFile, "%s: %s\n", prefix, message);
        fflush(logFile);
    }
}

bool App::Initialize(int argc, char** argv)
{
    for (int i = 1; i + 1 < argc; i++)
    {
        if (TextIsEqual(argv[i], "--smoke-test"))
            smokeTestSeconds = (float)atof(argv[i + 1]);
    }

    std::string appDir = GetApplicationDirectory();
    logFile = fopen((appDir + "TheLastDuel.log").c_str(), "w");
    SetTraceLogCallback(LogCallback);
#ifdef TLD_RELEASE
    SetTraceLogLevel(LOG_WARNING);
#else
    SetTraceLogLevel(LOG_INFO);
#endif

    TraceLog(LOG_INFO, "APP: %s %s (%s build)", TLD_GAME_TITLE, TLD_GAME_VERSION, TLD_BUILD_NAME);

    unsigned int flags = 0;
    if (settings.vsync)
        flags |= FLAG_VSYNC_HINT;
    if (settings.msaa > 0)
        flags |= FLAG_MSAA_4X_HINT;
#ifdef TLD_DEV_TOOLS
    flags |= FLAG_WINDOW_RESIZABLE;
#endif
    SetConfigFlags(flags);
    InitWindow(settings.screenWidth, settings.screenHeight, TLD_GAME_TITLE);
    if (!IsWindowReady())
    {
        TraceLog(LOG_FATAL, "APP: failed to create the window");
        return false;
    }
    if (settings.fullscreen)
        ToggleFullscreen();
    if (!settings.vsync)
        SetTargetFPS(settings.targetFps);

    // ESC belongs to the pause menu, never closes the game directly.
    SetExitKey(KEY_NULL);

    InitAudioDevice();
    if (IsAudioDeviceReady())
        SetMasterVolume(settings.masterVolume);
    else
        TraceLog(LOG_WARNING, "APP: audio device unavailable, continuing without sound");

    // A packaged game ships its assets in Data/ next to the exe. Builds running from
    // Build/<Config>/ read the Asset Cooker output in Build/Cooked/ directly.
    dataPath = appDir + "Data/";
    if (!DirectoryExists(dataPath.c_str()))
        dataPath = appDir + "../Cooked/";
    if (DirectoryExists(dataPath.c_str()))
        TraceLog(LOG_INFO, "APP: data path %s", dataPath.c_str());
    else
        TraceLog(LOG_WARNING, "APP: data path %s not found (run Tools/Cook.bat)", dataPath.c_str());

    PhysicsWorld::InitJolt();

#ifdef TLD_DEV_TOOLS
    ImGuiRaylibSetup();
    ImGui::GetIO().IniFilename = nullptr;
#endif

    ChangeScene(new MainMenuScene(*this));
    return true;
}

void App::ChangeScene(Scene* scene)
{
    delete pendingScene;
    pendingScene = scene;
}

void App::ApplyPendingScene()
{
    if (!pendingScene)
        return;
    if (currentScene)
    {
        currentScene->Shutdown();
        delete currentScene;
    }
    currentScene = pendingScene;
    pendingScene = nullptr;
    currentScene->Initialize();
}

void App::HandleGlobalInput()
{
    if (IsKeyPressed(KEY_F11) || (IsKeyPressed(KEY_ENTER) && IsKeyDown(KEY_LEFT_ALT)))
    {
        ToggleFullscreen();
        settings.fullscreen = IsWindowFullscreen();
    }
#ifdef TLD_DEV_TOOLS
    if (IsKeyPressed(KEY_F3))
        showDebugOverlay = !showDebugOverlay;
#endif
}

void App::Run()
{
    float elapsed = 0.0f;
    while (!WindowShouldClose() && !quitRequested)
    {
        ApplyPendingScene();
        HandleGlobalInput();

        // Clamp so a breakpoint or window drag does not produce a giant step.
        float deltaTime = GetFrameTime();
        if (deltaTime > 0.25f)
            deltaTime = 0.25f;
        currentScene->Update(deltaTime);

        BeginDrawing();
        currentScene->Draw();
#ifdef TLD_DEV_TOOLS
        ImGuiRaylibBegin();
        if (showDebugOverlay)
        {
            DrawDebugOverlay();
            currentScene->DrawDebugUI();
        }
        ImGuiRaylibEnd();
#endif
        elapsed += GetFrameTime();
        if (smokeTestSeconds > 0.0f && elapsed >= smokeTestSeconds)
        {
            Image screen = LoadImageFromScreen();
            std::string path = std::string(GetApplicationDirectory()) + "SmokeTest.png";
            ExportImage(screen, path.c_str());
            UnloadImage(screen);
            TraceLog(LOG_INFO, "APP: smoke test finished after %.1f s (%d FPS)", elapsed, GetFPS());
            quitRequested = true;
        }
        EndDrawing();
    }
}

#ifdef TLD_DEV_TOOLS
void App::DrawDebugOverlay()
{
    ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Debug (F3)"))
    {
        ImGui::Text("%s %s - %s build", TLD_GAME_TITLE, TLD_GAME_VERSION, TLD_BUILD_NAME);
        ImGui::Separator();
        ImGui::Text("FPS: %d (%.2f ms)", GetFPS(), GetFrameTime() * 1000.0f);
        ImGui::Text("Window: %d x %d%s", GetScreenWidth(), GetScreenHeight(), IsWindowFullscreen() ? " (fullscreen)" : "");
        ImGui::Text("OpenGL backend: %d", rlGetVersion());
        ImGui::Separator();
        ImGui::Text("raylib %s", RAYLIB_VERSION);
        ImGui::Text("Jolt %d.%d.%d", JPH_VERSION_MAJOR, JPH_VERSION_MINOR, JPH_VERSION_PATCH);
        ImGui::Text("GLM %d.%d.%d", GLM_VERSION_MAJOR, GLM_VERSION_MINOR, GLM_VERSION_PATCH);
        ImGui::Text("Dear ImGui %s", IMGUI_VERSION);
    }
    ImGui::End();
}
#endif

void App::Shutdown()
{
    if (currentScene)
    {
        currentScene->Shutdown();
        delete currentScene;
        currentScene = nullptr;
    }
    delete pendingScene;
    pendingScene = nullptr;

#ifdef TLD_DEV_TOOLS
    ImGuiRaylibShutdown();
#endif
    PhysicsWorld::ShutdownJolt();
    if (IsAudioDeviceReady())
        CloseAudioDevice();
    CloseWindow();

    TraceLog(LOG_INFO, "APP: shutdown complete");
    SetTraceLogCallback(nullptr);
    if (logFile)
    {
        fclose(logFile);
        logFile = nullptr;
    }
}
