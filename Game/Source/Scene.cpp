#include "Scene.h"
#include "GameObject.h"

#ifdef TLD_DEV_TOOLS
#include <imgui.h>
#endif

Scene::Scene(App& app) : app(app)
{
    camera.position = { 0.0f, 4.0f, 10.0f };
    camera.target = { 0.0f, 1.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

Scene::~Scene()
{
}

void Scene::Initialize()
{
    physics.Initialize();
}

void Scene::Shutdown()
{
    for (GameObject* object : objects)
    {
        object->Shutdown(*this);
        delete object;
    }
    objects.clear();
    physics.Shutdown();
}

GameObject* Scene::AddObject(GameObject* object)
{
    objects.push_back(object);
    object->Initialize(*this);
    return object;
}

void Scene::Update(float deltaTime)
{
    lastPhysicsSteps = physics.Step(deltaTime);
    for (GameObject* object : objects)
    {
        if (object->active)
            object->Update(*this, deltaTime);
    }
}

void Scene::Draw()
{
    ClearBackground(backgroundColor);
    BeginMode3D(camera);
    for (GameObject* object : objects)
    {
        if (object->active)
            object->Draw(*this);
    }
    EndMode3D();
    DrawUI();
}

#ifdef TLD_DEV_TOOLS
void Scene::DrawDebugUI()
{
    ImGui::SetNextWindowPos(ImVec2(10.0f, 200.0f), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("Scene"))
    {
        ImGui::Text("Objects: %d", (int)objects.size());
        ImGui::Text("Physics bodies: %u (active %u)", physics.physicsSystem->GetNumBodies(),
                    physics.physicsSystem->GetNumActiveBodies(JPH::EBodyType::RigidBody));
        ImGui::Text("Physics steps this frame: %d", lastPhysicsSteps);
        ImGui::Text("Camera: %.1f %.1f %.1f", camera.position.x, camera.position.y, camera.position.z);
    }
    ImGui::End();
}
#endif
