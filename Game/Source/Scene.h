#ifndef SCENE_H
#define SCENE_H

#include "Physics/PhysicsWorld.h"

#include <raylib.h>
#include <vector>

class App;
class GameObject;

// Base class for scenes: owns the camera, the GameObjects and the physics world.
class Scene
{
public:
    explicit Scene(App& app);
    virtual ~Scene();

    virtual void Initialize();
    virtual void Shutdown();
    virtual void Update(float deltaTime);
    virtual void Draw();

    // 2D interface drawn after the 3D world.
    virtual void DrawUI() {}

#ifdef TLD_DEV_TOOLS
    // ImGui panels, Debug/Development only.
    virtual void DrawDebugUI();
#endif

    // The scene takes ownership; the object is initialized immediately.
    GameObject* AddObject(GameObject* object);

    App& app;
    Camera3D camera = {};
    Color backgroundColor = { 196, 140, 92, 255 };
    std::vector<GameObject*> objects;
    PhysicsWorld physics;
    int lastPhysicsSteps = 0;
};

#endif
