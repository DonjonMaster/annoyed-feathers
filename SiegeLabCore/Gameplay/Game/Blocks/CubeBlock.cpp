#include "CubeBlock.h"

void CubeBlock::ConfigurePhysics()
{
  m_body_.setMass(1.5);
  m_box_.body = &m_body_;
  m_box_.halfSize = cyclone::Vector3(0.5, 0.5, 0.5);
  m_body_.setCanSleep(true);
  m_body_.setAwake(true);
}
