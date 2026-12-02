#pragma once
#include "core.h"

struct ProjectilePhysicsSettings
{
  ProjectilePhysicsSettings() = default;
  ProjectilePhysicsSettings(const cyclone::real _mass, const cyclone::real _radius, const cyclone::real _linear_damping = 1, const cyclone::real _angular_damping = 1) :
    mass(_mass), radius(_radius), linear_damping(_linear_damping), angular_damping(_angular_damping)
  {};
  
  cyclone::real mass;
  cyclone::real radius;
  cyclone::real linear_damping = 1;
  cyclone::real angular_damping = 1;
};
