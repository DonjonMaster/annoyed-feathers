#pragma once
#include <cstdint>

#include "Cyclone/include/body.h"
#include "SiegeLabCore/Gameplay/Scene/EntityId.h"
#include "SiegeLabCore/PhysicsWorld/ContactSnapshot.h"

enum class CollisionEventType
{
  Enter,
  Exit
};

struct CollisionEvent
{
  CollisionEventType type;
  EntityId idA;
  EntityId idB;
  cyclone::Vector3 point;
  cyclone::Vector3 normal;
  double closingSpeed = 0.0f;
  std::uint64_t stepIndex = 0;
  CollisionEndpoint endpointA;
  CollisionEndpoint endpointB;
};
