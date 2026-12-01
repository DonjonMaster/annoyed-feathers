#include "CubeBlock.h"

void CubeBlock::ConfigurePhysics()
{
  body_.setMass(1.5);
  box_.halfSize = cyclone::Vector3(0.5, 0.5, 0.5);
  body_.setCanSleep(true);
  body_.setAwake(true);
  box_.body = &body_;
}
