#include "CubeBlock.h"

CubeBlock::CubeBlock(float _half_size, cyclone::Vector3 _pos) :
  Block(_pos)
{
  m_box.halfSize = cyclone::Vector3(0.5, 0.5, 0.5);
}

void CubeBlock::ConfigurePhysics()
{
  m_body.setMass(1.5);
  m_box.body = &m_body;
  m_body.setCanSleep(true);
  m_body.setAwake(false);
}
