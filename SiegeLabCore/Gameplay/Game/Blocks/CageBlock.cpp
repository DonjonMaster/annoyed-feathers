#include "CageBlock.h"

#include "SiegeLabCore/Gameplay/Game/GameController.h"

void CageBlockListener::OnCollision(CollisionEvent _event)
{
  if (
    !_event.idA.IsValid() || !_event.idB.IsValid() ||
    (_event.idA != m_cage_block_id && _event.idB != m_cage_block_id)
  )
    return;
  
  if (
    _event.closingSpeed > 3.f &&
    _event.type == CollisionEventType::Enter
    )
  {
    GameController::GetInstance()->GetSceneObjects().RequestRemove(m_cage_block_id);
  }
}

CageBlock::CageBlock(const cyclone::Vector3& _pos) : Block(_pos)
{
}

CageBlock::~CageBlock()
{
  if (m_listener_token != std::numeric_limits<uint64_t>::max())
  {
    PhysicsWorld& pw = GameController::GetInstance()->GetPhysicsWorld();
    pw.GetEventDispatcher().Unsubscribe(m_listener_token);
  }
}

void CageBlock::ConfigurePhysics()
{
  m_body_.setInverseMass(0.0);
  m_box_.halfSize = cyclone::Vector3(0.35, 0.35, 0.35);
  m_box_.body = &m_body_;
  m_body_.setCanSleep(true);
  m_body_.setAwake(true);
}

void CageBlock::RegisterPhysics(PhysicsWorld& _world)
{
  Block::RegisterPhysics(_world);
  
  m_listener.m_cage_block_id = m_id_;
  _world.RegisterBox(m_id_, m_body_, m_box_);
  m_listener_token = _world.GetEventDispatcher().Subscribe(m_listener);
}

void CageBlock::Draw()
{
  Block::Draw();
}
