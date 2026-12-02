#include "GameController.h"

#include <algorithm>

#include "build/external/raylib-master/src/raylib.h"
#include "SiegeLabCore/Gameplay/Input/InputController.h"
#include "SiegeLabCore/Gameplay/Scene/SceneObjects.h"

namespace 
{
  const float kFixedDt = 1.0f / 60.0f;
  const float kMaxFrameDt = 0.25f;
}

void GameController::Run()
{
  Init();
  
  float accumulator = 0.0f;

  while (!WindowShouldClose())
  {
    const float dt = std::ranges::min(GetFrameTime(), kMaxFrameDt);
    const InputSnapshot inputs = m_input_controller.capture();
    
    ProcessInput();
    accumulator += dt;
    
    while (accumulator >= kFixedDt)
    {
      FixedTick(kFixedDt);
      accumulator -= kFixedDt;
    }
  }
  
  Destroy();
}

void GameController::Init()
{
  m_scene_objects = SceneObjects::GetInstance();
}

void GameController::Destroy()
{
}

void GameController::ProcessInput()
{
}

void GameController::FixedTick(const float dt)
{
  m_scene_objects->GetPhysicsWorld().Step(dt, true, true);
  m_scene_objects->FlushRemovals();
}

void GameController::Restart()
{
}
