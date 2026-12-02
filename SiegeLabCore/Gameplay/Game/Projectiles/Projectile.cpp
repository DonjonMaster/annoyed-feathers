#include "Projectile.h"

Projectile::Projectile(ProjectilePhysicsSettings _physics_settings) : m_physics_settings(_physics_settings)
{
  m_sphere.body = &GetBody();
  m_sphere.offset = cyclone::Matrix4();
}

void Projectile::Fire(ShotSettings settings)
{
  // TODO : Define the new body_ parameters based on settings
}

void Projectile::RegisterPhysics(PhysicsWorld& world)
{
  world.RegisterSphere(id_, body_, m_sphere);
}
