#pragma once
#include "SiegeLabCore/Gameplay/Camera/CameraManager.h"
#include "SiegeLabCore/Gameplay/Camera/OrbitCamera.h"
#include "SiegeLabCore/Gameplay/Launcher/TrajectoryPredictor.h"
#include "SiegeLabCore/Gameplay/Scene/SceneObjects.h"

class GameContext
{

public:
  GameContext() : m_trajectory_predictor(m_physics_world) {}
  
  float m_dt = 0.0f;
  InputSnapshot m_input_snapshot;
  InputController m_input_controller;
  
  SceneObjects m_scene_objects;
  PhysicsWorld m_physics_world;
  
  CameraManager m_camera_manager;
  OrbitCamera m_orbit_camera;
  
  Launcher m_launcher;
  ShotSettings m_shot_settings;
  TrajectoryPredictor m_trajectory_predictor;
  TrajectoryPrediction m_shot_prediction;
};
