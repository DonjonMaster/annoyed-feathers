#include "Block.h"

#include <cmath>
#include <raylib.h>
#include <rlgl.h>

#include "SiegeLabCore/Gameplay/Game/GameController.h"

Block::Block(const cyclone::Vector3& _pos)
{
  m_box.body = &m_body;
  m_body.setPosition(_pos);
}

void Block::RegisterPhysics(PhysicsWorld& _world)
{
  m_body.setDamping(0.98, 0.85);
  m_body.setAcceleration({0, -9.81, 0});
  
  // Inertia only apply if InverseMass is above 0
  if (m_body.getInverseMass() > 0)
  {
    cyclone::Matrix3 inertiaTensor;
    inertiaTensor.setBlockInertiaTensor(m_box.halfSize, m_body.getMass());
    m_body.setInertiaTensor(inertiaTensor);
  }
  
  _world.RegisterBox(m_id_, m_body, m_box);
}

void Block::Draw()
{
  const auto p = m_body.getPosition();
  const auto s = m_box.halfSize;
  const auto q = m_body.getOrientation();

  const float x = static_cast<float>(q.i);
  const float y = static_cast<float>(q.j);
  const float z = static_cast<float>(q.k);
  const float w = static_cast<float>(q.r);
  const float sinHalfAngle = std::sqrt(x * x + y * y + z * z);

  Vector3 axis = {0.0f, 1.0f, 0.0f};
  if (sinHalfAngle > 1e-6f)
    axis = {x / sinHalfAngle, y / sinHalfAngle, z / sinHalfAngle};

  const float angleDegrees =
    2.0f * std::atan2(sinHalfAngle, w) * 57.295779513f;

  rlPushMatrix();
  rlTranslatef(p.x, p.y, p.z);
  rlRotatef(angleDegrees, axis.x, axis.y, axis.z);
  
  DrawCube({ 0.f, 0.f, 0.f },
           2.f * s.x, 2.f * s.y, 2.0f * s.z, m_color);
  DrawCubeWires({ 0.f, 0.f, 0.f },
                2.f * s.x, 2.f * s.y, 2.f * s.z, WHITE);
  
  rlPopMatrix();
}