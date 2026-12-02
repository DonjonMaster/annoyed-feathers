#pragma once
#include "ProjectilePhysicsSettings.h"
#include "SiegeLabCore/Gameplay/Game/GameEntity.h"
#include "SiegeLabCore/Gameplay/Launcher/ShotSettings.h"

class Projectile : public GameEntity
{
public:
  Projectile(ProjectilePhysicsSettings _physics_settings);
  
  void Fire(ShotSettings _settings);
  void RegisterPhysics(PhysicsWorld& _world) override;
  void Draw() override;
  
  // Get physics settings
  const ProjectilePhysicsSettings& GetPhysicsSettings() const { return m_physics_settings; }

protected:
  ProjectilePhysicsSettings m_physics_settings;
  cyclone::CollisionSphere m_sphere;
  
};
