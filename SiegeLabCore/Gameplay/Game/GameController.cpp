#include "GameController.h"

#include <raylib.h>

#include "State Machine/GameStates/StartState.h"
#include "State Machine/GameStates/PlayingState.h"
#include "State Machine/GameStates/GameOverState.h"

GameController* GameController::m_instance = nullptr;
namespace 
{
  const float kFixedDt = 1.0f / 60.0f;
  const float kMaxFrameDt = 0.25f;
}

GameController::GameController() : m_context(GameContext())
{
}

void GameController::Init()
{
  m_state_machine = new FSM::StateMachine<GameContext>;
  
  StartState* start_state = m_state_machine->CreateState<StartState>();
  PlayingState* playing_state = m_state_machine->CreateState<PlayingState>();
  GameOverState* game_over_state = m_state_machine->CreateState<GameOverState>();
  
  start_state->AddTransition(
    [&](GameContext _context)
    { return m_context.m_input_snapshot.IsDown(InputButton::kFire); },
    playing_state
  );
  
  playing_state->AddTransition(
    [&](GameContext _context)
    { return !m_context.m_scene_objects.Get(EntityId(7, 0)); },
    game_over_state
  );
  
  game_over_state->AddTransition(
    [&](GameContext _context)
    { return m_context.m_input_snapshot.IsDown(InputButton::kFire); },
    start_state
  );
  
  m_state_machine->Init(start_state, m_context);
  
  /*
  m_context.m_camera_manager.SetActive(&m_orbit_camera);
  cyclone::CollisionPlane ground;
  ground.direction = cyclone::Vector3(0, 1, 0);
  ground.offset = 0;
  m_physics_world.RegisterPlane(ground);
  
  m_scene_objects.CreateEntity<PillarBlock>(cyclone::Vector3(5, 1.5, 0));
  m_scene_objects.CreateEntity<CubeBlock>(0.5, cyclone::Vector3{5, 3.5, 0});
  m_scene_objects.CreateEntity<CageBlock>(cyclone::Vector3{8, 0.35, 0});
  */
}

void GameController::Destroy()
{
  delete m_state_machine;
}

void GameController::Run()
{
  float accumulator = 0.0f;

  while (!WindowShouldClose())
  {
    const float dt = std::ranges::min(GetFrameTime(), kMaxFrameDt);
    
    ProcessInput();
    
    accumulator += dt;
    
    while (accumulator >= kFixedDt)
    {
      FixedTick(kFixedDt);
      accumulator -= kFixedDt;
    }
    
    // Once simulation is completely updated, render everything
    Render();
  }
}

void GameController::ProcessInput()
{
  m_context.m_input_snapshot = m_context.m_input_controller.Capture();
}

void GameController::FixedTick(const float _dt)
{
  m_context.m_dt = _dt;
  m_state_machine->Update(m_context);
  
  /*
  m_physics_world.Step(_dt);
  m_orbit_camera.Update(m_input_snapshot, _dt);
  
  m_launcher.Aim(m_input_snapshot);
  m_shot_settings = m_launcher.GetShotSettings();
  m_launcher.TryFire(m_input_snapshot, m_shot_settings, m_scene_objects);
  m_shot_prediction = m_trajectory_predictor.PredictUntilFirstContact(m_shot_settings);
  
  m_scene_objects.FlushRemovals();
  */
}

void GameController::Render()
{
  BeginDrawing();
  ClearBackground(Color(105, 206, 235));
  EndDrawing();
  
  /*BeginDrawing();
  
  ClearBackground(Color(105, 206, 235));
  
  BeginMode3D(m_orbit_camera);
  
  DrawPlane(Vector3(), Vector2(8000, 8000), DARKGREEN);
  
  m_scene_objects.Draw();

  // Draw launcher with its shot settings
  const cyclone::Vector3 o = m_shot_settings.origin;
  
  DrawCylinderEx(
    Vector3(0, 0.25, 0), Vector3(o.x, o.y, o.z),
    0.35f, 0.4f, 24, BLACK);
  
  if (m_shot_prediction.positions.size() > 1)
  {
    for (int i = 0; i < m_shot_prediction.positions.size() - 2; ++i)
    {
      cyclone::Vector3 s = m_shot_prediction.positions[i];
      cyclone::Vector3 e = m_shot_prediction.positions[i + 1];
      DrawLine3D(Vector3(s.x, s.y, s.z), Vector3(e.x, e.y, e.z), RED);
    }
  }
  
  
  EndMode3D();
  
  EndDrawing();*/
}

void GameController::Restart()
{
}
