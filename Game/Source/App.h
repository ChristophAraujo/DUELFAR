#ifndef APP_H
#define APP_H

#include "GameSettings.h"

#include <string>

class Scene;

// Owns the window, global input, the active scene and the game loop.
class App
{
public:
    bool Initialize(int argc, char** argv);
    void Run();
    void Shutdown();

    // Takes ownership. The switch happens at the start of the next frame.
    void ChangeScene(Scene* scene);

    GameSettings settings;
    std::string dataPath;   // cooked assets folder, with trailing slash
    bool quitRequested = false;

    // --smoke-test <seconds>: run, save SmokeTest.png next to the exe and quit. Used to validate builds.
    float smokeTestSeconds = 0.0f;

private:
    void ApplyPendingScene();
    void HandleGlobalInput();
#ifdef TLD_DEV_TOOLS
    void DrawDebugOverlay();
    bool showDebugOverlay = true;
#endif

    Scene* currentScene = nullptr;
    Scene* pendingScene = nullptr;
};

#endif
