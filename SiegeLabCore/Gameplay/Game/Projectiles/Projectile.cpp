#include "Projectile.h"

Projectile::Projectile(ProjectilePhysicsSettings _physics_settings) : m_physics_settings(_physics_settings)
{
  m_sphere.body = &GetBody();
  m_sphere.offset = cyclone::Matrix4();
}

void Projectile::Fire(ShotSettings _settings)
{
  // TODO : Define the new body parameters based on settings
}

void Projectile::RegisterPhysics(PhysicsWorld& _world)
{
  _world.RegisterSphere(m_id_, m_body_, m_sphere);
}
