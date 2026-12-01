#pragma once
#include "SiegeLabCore/Gameplay/Input/InputController.h"
#include "SiegeLabCore/Gameplay/Scene/SceneObjects.h"

class GameController
{
public:
  void Run();

private:
  void Init();
  void Destroy();
  void ProcessInput();
  void FixedTick(float dt);
  void Restart();
  
  InputController m_input_controller;
  SceneObjects* m_scene_objects;
};
