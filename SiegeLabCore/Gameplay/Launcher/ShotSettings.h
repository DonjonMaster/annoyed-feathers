#pragma once
#include "core.h"
#include "SiegeLabCore/Gameplay/Game/Projectiles/ProjectilePhysicsSettings.h"

struct ShotSettings
{
  enum KindEnum
  {
    kStandard,
    kHeavy
  };
  cyclone::Vector3 origin;
  cyclone::Vector3 velocity;
  ProjectilePhysicsSettings physics_settings;
  KindEnum kind;
};
