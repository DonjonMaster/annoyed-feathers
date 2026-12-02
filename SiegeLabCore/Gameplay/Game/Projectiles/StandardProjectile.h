#pragma once
#include "Projectile.h"

class StandardProjectile : public Projectile
{
public:
  StandardProjectile() : Projectile(ProjectilePhysicsSettings(1.0, 0.28, 0.99, 0.99)) {};
  void ConfigurePhysics() override;
};
