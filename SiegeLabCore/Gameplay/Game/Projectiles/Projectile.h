#pragma once
#include "ProjectilePhysicsSettings.h"
#include "SiegeLabCore/Gameplay/Game/GameEntity.h"
#include "SiegeLabCore/Gameplay/Launcher/ShotSettings.h"

class ProjectileListener : public ICollisionListener
{
public:
  void OnCollision(CollisionEvent _event) override;
  
  EntityId m_entity_id;
  cyclone::Vector3 m_collision_point;
};

class Projectile : public GameEntity
{
public:
  Projectile(ProjectilePhysicsSettings _physics_settings);
  ~Projectile() override;
  
  void Fire(ShotSettings _settings);
  void RegisterPhysics(PhysicsWorld& _world) override;
  void Draw() override;
  
  // Get physics settings
  const ProjectilePhysicsSettings& GetPhysicsSettings() const { return m_physics_settings; }

protected:
  ProjectilePhysicsSettings m_physics_settings;
  cyclone::CollisionSphere m_sphere;
  ProjectileListener m_listener;
  uint64_t m_listener_token = -1;
};
