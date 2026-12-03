#pragma once
#include "SiegeLabCore/Gameplay/Game/Blocks/CageBlock.h"
#include "SiegeLabCore/Gameplay/Game/Blocks/CubeBlock.h"
#include "SiegeLabCore/Gameplay/Game/Blocks/PillarBlock.h"
#include "SiegeLabCore/Gameplay/Game/State Machine/GameContext.h"
#include "SiegeLabCore/Gameplay/Game/State Machine/State.h"

class PlayingState : public FSM::State<GameContext>
{
  void Enter(GameContext& _context) override
  {
    _context.m_camera_manager.SetActive(&_context.m_orbit_camera);
    cyclone::CollisionPlane ground;
    ground.direction = cyclone::Vector3(0, 1, 0);
    ground.offset = 0;
    _context.m_physics_world.RegisterPlane(ground);
  
    _context.m_scene_objects.CreateEntity<PillarBlock>(cyclone::Vector3(5, 1.5, 0));
    _context.m_scene_objects.CreateEntity<CubeBlock>(0.5, cyclone::Vector3{5, 3.5, 0});
    _context.m_scene_objects.CreateEntity<CageBlock>(cyclone::Vector3{8, 0.35, 0});
  }
  
  void Execute(GameContext& _context, const float _dt) override
  {
    _context.m_orbit_camera.Update(_context.m_input_snapshot, _dt);
    
    _context.m_physics_world.Step(_dt);
    
    _context.m_launcher.Aim(_context.m_input_snapshot);
    _context.m_shot_settings = _context.m_launcher.GetShotSettings();
    _context.m_shot_prediction = _context.m_trajectory_predictor.PredictUntilFirstContact(_context.m_shot_settings);
    _context.m_launcher.TryFire(_context.m_input_snapshot, _context.m_shot_settings, _context.m_scene_objects);

    _context.m_scene_objects.FlushRemovals();
  }
  
  void Render(GameContext& _context) override
  {
    ClearBackground(Color(105, 206, 235));

    BeginMode3D(_context.m_orbit_camera);

    DrawPlane(Vector3(), Vector2(8000, 8000), DARKGREEN);

    _context.m_scene_objects.Draw();

    // Draw launcher with its shot settings
    const cyclone::Vector3 o = _context.m_shot_settings.origin;

    DrawCylinderEx(Vector3(0, 0.25, 0), Vector3(o.x, o.y, o.z),
      0.35f, 0.4f, 24, BLACK);

    if (_context.m_shot_prediction.positions.size() > 1)
    {
      for (int i = 0; i < _context.m_shot_prediction.positions.size() - 2; ++i)
      {
        const cyclone::Vector3 s = _context.m_shot_prediction.positions[i];
        const cyclone::Vector3 e = _context.m_shot_prediction.positions[i + 1];
        DrawLine3D(Vector3(s.x, s.y, s.z), Vector3(e.x, e.y, e.z), RED);
      }
    }
    
    EndMode3D();
  }
  
  void Exit(GameContext& _context) override
  {
    
  }
};