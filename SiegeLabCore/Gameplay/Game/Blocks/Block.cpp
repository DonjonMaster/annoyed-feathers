#include "Block.h"

#include <raylib.h>

Block::Block(cyclone::Vector3 _pos)
{
  body_.setPosition(_pos);
}

void Block::RegisterPhysics(PhysicsWorld& world)
{
  body_.setDamping(0.98, 0.85);
  body_.setAcceleration({0, -9.81, 0});
  // Inertia
  cyclone::Matrix3 inertiaTensor;
  inertiaTensor.setBlockInertiaTensor(box_.halfSize, body_.getMass());
  body_.setInertiaTensor(inertiaTensor);
  
  box_.body = &body_;
  
  world.RegisterBox(id_, body_, box_);
}

void Block::Draw()
{
  const cyclone::Vector3 p = body_.getPosition();
  const cyclone::Vector3 s = box_.halfSize;
  DrawCube(Vector3(p.x, p.y, p.z), 2.0f * s.x, 2.0f * s.y, 2.0f * s.z, WHITE);
}
