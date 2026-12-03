#pragma once
#include "CollisionEvent.h"

class ICollisionListener
{
public:
  virtual ~ICollisionListener() = default;
  virtual void OnCollision(CollisionEvent _event) = 0;
};
