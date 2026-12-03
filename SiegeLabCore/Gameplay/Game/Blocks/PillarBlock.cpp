#include "PillarBlock.h"

void PillarBlock::ConfigurePhysics()
{
  m_body.setMass(0.0005);
  m_box.body = &m_body;
  m_box.halfSize = {0.5, 1.5, 0.5};
  m_body.setCanSleep(true);
  m_body.setAwake(false);
}
