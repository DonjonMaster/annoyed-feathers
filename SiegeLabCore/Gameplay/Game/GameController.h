#pragma once
#include "SiegeLabCore/Gameplay/Camera/CameraManager.h"
#include "SiegeLabCore/Gameplay/Camera/OrbitCamera.h"
#include "SiegeLabCore/Gameplay/Launcher/Launcher.h"
#include "SiegeLabCore/Gameplay/Scene/SceneObjects.h"
#include "SiegeLabCore/PhysicsWorld/PhysicsWorld.h"
#include "SiegeLabCore/Gameplay/Input/InputController.h"
#include "SiegeLabCore/Gameplay/Launcher/TrajectoryPredictor.h"
#include "SiegeLabCore/Gameplay/Scene/SceneObjects.h"

class GameController
{
public:
  GameController() : m_trajectory_predictor(m_physics_world) {}
  
  void Run();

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
    return m_physics_world;
  }
  
  // Get SceneObjects instance of the game
  SceneObjects& GetSceneObjects()
  {
    return m_scene_objects;
  }
  
private:
  void Init();
  void Destroy();
  void ProcessInput();
  void FixedTick(float _dt);
  void Render();
  void Restart();
  
  // Static instance of the game controller
  static GameController* m_instance;
  
  // Contains all objects of the scene
  SceneObjects m_scene_objects;
  
  // Handle objects physics in the world
  PhysicsWorld m_physics_world;
  
  // Manage player's inputs
  InputController m_input_controller;
  InputSnapshot m_input_snapshot;
  
  // Handle player's camera
  CameraManager m_camera_manager;
  OrbitCamera m_orbit_camera;
  
  // Launcher goes pew!
  Launcher m_launcher;
  ShotSettings m_shot_settings;
  TrajectoryPredictor m_trajectory_predictor;
  TrajectoryPrediction m_shot_prediction;
};
