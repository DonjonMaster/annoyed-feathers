#include "HeavyProjectile.h"

void HeavyProjectile::ConfigurePhysics()
{
  double mass = 2.0;
  double radius = 0.36;
  double inertia = 0.4 * mass * radius * radius;
  
  cyclone::Matrix3 inertiaTensor;
  inertiaTensor.setDiagonal(inertia, inertia, inertia);
  
  auto& body = GetBody();
  body.setMass(mass);
  body.setInertiaTensor(inertiaTensor);
  body.setDamping(0.99, 0.99);
  body.setCanSleep(false);
  body.setAwake(true);
  
  sphere_.radius = radius;
  sphere_.body = &body;
}
