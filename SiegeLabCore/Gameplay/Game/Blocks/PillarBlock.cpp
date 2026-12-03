#include "PillarBlock.h"

void PillarBlock::ConfigurePhysics()
{
  m_body_.setMass(0.0005);
  m_box.body = &m_body_;
  m_box.halfSize = {0.5, 1.5, 0.5};
  m_body_.setCanSleep(true);
  m_body_.setAwake(false);
}
