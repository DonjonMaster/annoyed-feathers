#pragma once
#include "Block.h"

class CageBlockListener : public ICollisionListener
{
public:
  void OnCollision(CollisionEvent _event) override;
  
  EntityId m_cage_block_id;
};

class CageBlock : public Block
{
public:
  CageBlock(const cyclone::Vector3& _pos);
  ~CageBlock();
  void ConfigurePhysics() override;
  void RegisterPhysics(PhysicsWorld& _world) override;
  void Draw() override;

  // Threshold of damage caused by hit for cage to be destroyed
  cyclone::real m_break_threshold;
  
private:
  CageBlockListener m_listener;
  uint64_t m_listener_token;
};
