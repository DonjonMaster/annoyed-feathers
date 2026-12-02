#include "PillarBlock.h"

void PillarBlock::ConfigurePhysics()
{
  body_.setMass(3.0);
  box_.halfSize = {0.5, 1.5, 0.5};
  body_.setCanSleep(true);
  body_.setAwake(false);
  box_.body = &body_;
}
