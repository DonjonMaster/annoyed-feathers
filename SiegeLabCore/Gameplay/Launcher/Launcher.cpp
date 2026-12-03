#include "Launcher.h"

#include <algorithm>

#include <raymath.h>

#include "core.h"
#include "SiegeLabCore/Gameplay/Game/Projectiles/HeavyProjectile.h"
#include "SiegeLabCore/Gameplay/Game/Projectiles/StandardProjectile.h"
#include "SiegeLabCore/Gameplay/Scene/SceneObjects.h"

void Launcher::Aim(const InputSnapshot& _input)
{
  int yaw_direction = 0;
  if (_input.IsDown(InputButton::kLauncherLeft)) yaw_direction -= 1;
  if (_input.IsDown(InputButton::kLauncherRight)) yaw_direction += 1;

  int pitch_direction = 0;
  if (_input.IsDown(InputButton::kLauncherUp)) pitch_direction += 1;
  if (_input.IsDown(InputButton::kLauncherDown)) pitch_direction -= 1;

  int delta_speed = 0;
  if (_input.IsDown(InputButton::kLauncherSpeedUp)) delta_speed += 1;
  if (_input.IsDown(InputButton::kLauncherSpeedDown)) delta_speed -= 1;

  // Apply new values if necessary
  if (yaw_direction != 0)
    SetYaw(m_yaw + yaw_direction);

  if (pitch_direction != 0)
    SetPitch(m_pitch + pitch_direction);

  if (delta_speed != 0)
    SetSpeed(m_speed + delta_speed);

  // Change kind if an input is pressed
  if (_input.IsPressed(InputButton::kLauncherSelectKindStandard))
  {
    m_physics_settings = StandardProjectile().GetPhysicsSettings();
    m_kind = ShotSettings::kStandard;
  }
  if (_input.IsPressed(InputButton::kLauncherSelectKindHeavy))
  {
    m_physics_settings = HeavyProjectile().GetPhysicsSettings();
    m_kind = ShotSettings::kHeavy;
  }
}

void Launcher::TryFire(const InputSnapshot& _input_snapshot,
  const ShotSettings& _shot_settings, SceneObjects& _scene_objects)
{
  if (
    _input_snapshot.IsPressed(InputButton::kFire) &&
    !_scene_objects.Get(m_active_id)
    )
  {
    if (_shot_settings.kind == ShotSettings::kStandard)
      m_active_id = _scene_objects.CreateEntity<StandardProjectile>();
    else
      m_active_id = _scene_objects.CreateEntity<HeavyProjectile>();
    
    GameEntity* entity = _scene_objects.Get(m_active_id);
    if (const auto projectile = dynamic_cast<Projectile*>(entity))
    {
      projectile->Fire(_shot_settings);
      ++m_current_fire_count; 
    }
  }
}

ShotSettings Launcher::GetShotSettings() const
{
  const float a = m_yaw * DEG2RAD;
  const float e = m_pitch * DEG2RAD;

  // Direction made of azimuth (yaw) and elevations (pitch)
  cyclone::Vector3 direction =
  {
    cosf(e) * cosf(a),
    sinf(e),
    cosf(e) * sinf(a)
  };

  direction.normalise();

  // Make shot settings :)
  ShotSettings shot_settings;
  shot_settings.origin = direction * 1.25f + cyclone::Vector3(0, 0.65, 0);
  shot_settings.velocity = direction * m_speed;
  shot_settings.physics_settings = m_physics_settings;
  shot_settings.kind = m_kind;

  return shot_settings;
}

void Launcher::SetYaw(const float _yaw)
{
  m_yaw = std::clamp(_yaw, -30.f, 30.f);
}

void Launcher::SetPitch(const float _pitch)
{
  m_pitch = std::clamp(_pitch, 5.f, 55.f);
}

void Launcher::SetSpeed(const int _speed)
{
  m_speed = std::clamp(_speed, 8, 22);
}
