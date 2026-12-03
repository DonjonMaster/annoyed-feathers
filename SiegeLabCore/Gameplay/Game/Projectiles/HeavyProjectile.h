#pragma once
#include "Projectile.h"

class HeavyProjectile : public Projectile
{
public:
  HeavyProjectile() : Projectile(ProjectilePhysicsSettings(2.0, 0.36, 0.99, 0.99)) {};
  
  void ConfigurePhysics() override;
};
