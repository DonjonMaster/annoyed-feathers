#include "Projectile.h"

#include <raylib.h>

Projectile::Projectile(ProjectilePhysicsSettings _physics_settings) : m_physics_settings(_physics_settings)
{
  m_sphere.body = &GetBody();
  m_sphere.offset = cyclone::Matrix4();
}

void Projectile::Fire(ShotSettings _settings)
{
  m_body_.setPosition(_settings.origin);
  m_body_.setVelocity(_settings.velocity);
  m_body_.setAcceleration(cyclone::Vector3{0, -9.81, 0});
}

void Projectile::RegisterPhysics(PhysicsWorld& _world)
{
  _world.RegisterSphere(m_id_, m_body_, m_sphere);
}

void Projectile::Draw()
{
  cyclone::Vector3 pos = m_body_.getPosition();
  DrawSphere(Vector3(pos.x, pos.y, pos.z), m_sphere.radius, RED);
}
