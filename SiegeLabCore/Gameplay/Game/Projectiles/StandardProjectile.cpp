#include "StandardProjectile.h"

void StandardProjectile::ConfigurePhysics()
{
  const double mass = m_physics_settings.mass;
  const double radius = m_physics_settings.radius;
  const double inertia = 0.4 * mass * radius * radius;
  
  cyclone::Matrix3 inertiaTensor;
  inertiaTensor.setDiagonal(inertia, inertia, inertia);
  
  auto& body = GetBody();
  body.setMass(mass);
  body.setInertiaTensor(inertiaTensor);
  body.setDamping(m_physics_settings.linear_damping, m_physics_settings.angular_damping);
  body.setCanSleep(true);
  body.setAwake(false);
  
  m_sphere.radius = radius;
  m_sphere.body = &body;
}
