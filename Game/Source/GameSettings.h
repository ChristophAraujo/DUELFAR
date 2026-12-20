#ifndef GAME_SETTINGS_H
#define GAME_SETTINGS_H

// Graphics, audio, resolution and control settings.
// Persistence and the settings menu arrive in Milestone 03.
struct GameSettings
{
    int screenWidth = 1600;
    int screenHeight = 900;
    bool fullscreen = false;
    bool vsync = true;
    int targetFps = 144;        // used when vsync is off; 0 = unlimited
    int msaa = 4;               // 0 or 4

    int shadowQuality = 2;      // 0 = off, 1 = low, 2 = medium, 3 = high

    float mouseSensitivity = 1.0f;
    bool invertMouseY = false;

    float masterVolume = 1.0f;
    float musicVolume = 0.7f;
    float sfxVolume = 1.0f;
};

#endif
