#pragma once
#include "SiegeLabCore/Gameplay/Input/InputController.h"
#include "SiegeLabCore/Gameplay/Launcher/Launcher.h"
#include "State Machine/GameContext.h"
#include "State Machine/StateMachine.h"

class GameController
{
public:
  GameController();
  ~GameController() = default;
  
  void Init();
  void Run();
  void Destroy();

  // Get the controller instance of the game
  static GameController* GetInstance()
  {
    if (!m_instance)
      m_instance = new GameController();
    return m_instance;
  }
  
  // Get PhysicsWorld instance of the game
  PhysicsWorld& GetPhysicsWorld()
  {
    return m_context.m_physics_world;
  }
  
  // Get SceneObjects instance of the game
  SceneObjects& GetSceneObjects()
  {
    return m_context.m_scene_objects;
  }
  
private:
  void ProcessInput();
  void FixedTick(float _dt);
  void Render();
  void Restart();
  
  static GameController* m_instance;
  GameContext m_context;
  FSM::StateMachine<GameContext>* m_state_machine;
};
