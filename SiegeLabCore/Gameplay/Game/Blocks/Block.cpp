#include "Block.h"

#include <raylib.h>

Block::Block(const cyclone::Vector3& _pos)
{
  m_body_.setPosition(_pos);
}

void Block::RegisterPhysics(PhysicsWorld& _world)
{
  m_body_.setDamping(0.98, 0.85);
  m_body_.setAcceleration({0, -9.81, 0});
  
  // Inertia
  cyclone::Matrix3 inertiaTensor;
  inertiaTensor.setBlockInertiaTensor(m_box_.halfSize, m_body_.getMass());
  m_body_.setInertiaTensor(inertiaTensor);
  
  m_box_.body = &m_body_;
  
  _world.RegisterBox(m_id_, m_body_, m_box_);
}

void Block::Draw()
{
  const cyclone::Vector3 p = m_body_.getPosition();
  const cyclone::Vector3 s = m_box_.halfSize;
  DrawCube(Vector3(p.x, p.y, p.z), 2.0f * s.x, 2.0f * s.y, 2.0f * s.z, WHITE);
}
