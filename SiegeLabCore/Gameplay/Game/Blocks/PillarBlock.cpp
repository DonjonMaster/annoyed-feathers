#include "PillarBlock.h"

void PillarBlock::ConfigurePhysics()
{
  m_body_.setMass(3.0);
  m_box_.body = &m_body_;
  m_box_.halfSize = {0.5, 1.5, 0.5};
  m_body_.setCanSleep(true);
  m_body_.setAwake(false);
}
