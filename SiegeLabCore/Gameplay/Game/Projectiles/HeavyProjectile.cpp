#include "HeavyProjectile.h"

void HeavyProjectile::ConfigurePhysics()
{
  const double mass = m_physics_settings.mass;
  const double radius = m_physics_settings.radius;
  const double inertia = 0.4 * mass * radius * radius;
  
  cyclone::Matrix3 inertiaTensor;
  inertiaTensor.setDiagonal(inertia, inertia, inertia);
  
  auto& body = GetBody();
  body.setMass(mass);
  body.setInertiaTensor(inertiaTensor);
  body.setDamping(0.99, 0.99);
  body.setCanSleep(true);
  body.setAwake(false);
  
  m_sphere.radius = radius;
  m_sphere.body = &body;
}
