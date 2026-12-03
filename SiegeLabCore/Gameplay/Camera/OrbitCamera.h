#pragma once
#include "ICameraController.h"
#include "SiegeLabCore/Gameplay/Input/InputController.h"

class OrbitCamera : public ICameraController, public Camera3D
{
public:
  void Update(const InputSnapshot& _input, float _dt) override;
  Vector3 GetPosition() const;
  
private:
  void UpdateCamera3D();
  
  Vector3 m_target = {0, 0.75, 0};
  float m_yaw = -35.f;
  float m_pitch = 30.f;
  float m_rotation_speed = 100.0f;
  float m_radius = 10.f;
};
