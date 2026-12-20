#ifndef MAIN_MENU_SCENE_H
#define MAIN_MENU_SCENE_H

#include "Scene.h"

// Title screen. For now a technical placeholder that exercises rendering, physics and input;
// the real western main menu arrives in Milestone 03.
class MainMenuScene : public Scene
{
public:
    using Scene::Scene;

    void Initialize() override;
    void Update(float deltaTime) override;
    void DrawUI() override;

private:
    void DropCrate();

    float cameraAngle = 0.0f;
    float dropTimer = 0.0f;
    int cratesDropped = 0;
};

#endif
