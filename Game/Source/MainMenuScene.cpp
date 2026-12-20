#include "MainMenuScene.h"
#include "App.h"
#include "BuildConfig.h"
#include "GameObjects/PropObject.h"

#include <cmath>

static const int MAX_DROPPED_CRATES = 40;

void MainMenuScene::Initialize()
{
    Scene::Initialize();

    PropObject* ground = new PropObject();
    ground->name = "Ground";
    ground->position = glm::vec3(0.0f, -0.5f, 0.0f);
    ground->size = glm::vec3(40.0f, 1.0f, 40.0f);
    ground->color = { 181, 132, 82, 255 };
    AddObject(ground);

    // A few static barrels-and-crates stand-ins around the drop zone.
    const glm::vec3 staticCrates[] = { { -4.0f, 0.5f, -2.0f }, { 4.5f, 0.5f, -1.0f }, { -3.0f, 0.5f, 3.5f } };
    for (const glm::vec3& cratePosition : staticCrates)
    {
        PropObject* crate = new PropObject();
        crate->name = "Crate";
        crate->position = cratePosition;
        crate->color = { 120, 80, 45, 255 };
        AddObject(crate);
    }

    physics.physicsSystem->OptimizeBroadPhase();
}

void MainMenuScene::DropCrate()
{
    PropObject* crate = new PropObject();
    crate->name = "Falling Crate";
    float offset = (float)(cratesDropped % 7) - 3.0f;
    crate->position = glm::vec3(offset * 0.35f, 8.0f, std::sin((float)cratesDropped) * 0.8f);
    crate->rotation = glm::angleAxis((float)cratesDropped * 0.7f, glm::normalize(glm::vec3(1.0f, 1.0f, 0.3f)));
    crate->size = glm::vec3(0.8f);
    crate->dynamic = true;
    crate->color = (cratesDropped % 2) ? Color{ 150, 100, 55, 255 } : Color{ 110, 70, 40, 255 };
    AddObject(crate);
    cratesDropped++;
}

void MainMenuScene::Update(float deltaTime)
{
    if (IsKeyPressed(KEY_ESCAPE))
        app.quitRequested = true;

    dropTimer -= deltaTime;
    if ((dropTimer <= 0.0f || IsKeyPressed(KEY_SPACE)) && cratesDropped < MAX_DROPPED_CRATES)
    {
        DropCrate();
        dropTimer = 0.6f;
    }

    cameraAngle += deltaTime * 0.15f;
    camera.position = { std::cos(cameraAngle) * 14.0f, 6.0f, std::sin(cameraAngle) * 14.0f };
    camera.target = { 0.0f, 1.0f, 0.0f };

    Scene::Update(deltaTime);
}

void MainMenuScene::DrawUI()
{
    const int width = GetScreenWidth();
    const char* title = "THE LAST DUEL";
    const int titleSize = 72;
    int titleWidth = MeasureText(title, titleSize);
    DrawText(title, (width - titleWidth) / 2 + 3, 63, titleSize, { 30, 18, 10, 200 });
    DrawText(title, (width - titleWidth) / 2, 60, titleSize, { 222, 184, 110, 255 });

    const char* subtitle = "THE WEST NEVER FORGETS";
    int subtitleWidth = MeasureText(subtitle, 24);
    DrawText(subtitle, (width - subtitleWidth) / 2, 140, 24, { 245, 230, 200, 255 });

    const char* hint = TextFormat("Milestone 01 - base tecnica  |  %s build  |  SPACE: soltar caixa  |  F11: tela cheia  |  ESC: sair",
                                  TLD_BUILD_NAME);
    DrawText(hint, 20, GetScreenHeight() - 34, 18, { 40, 24, 14, 255 });
}
