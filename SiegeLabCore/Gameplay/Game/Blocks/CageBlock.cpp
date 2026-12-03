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
  m_color = ORANGE;
  m_outline = YELLOW;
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
  
  cyclone::Matrix3 inverse_inertia_tensor;
  for (unsigned i = 0; i < 9; ++i)
    inverse_inertia_tensor.data[i] = 0;
  m_body_.setInverseInertiaTensor(inverse_inertia_tensor);
  
  m_box.halfSize = cyclone::Vector3(0.35, 0.35, 0.35);
  m_box.body = &m_body_;
  m_body_.setCanSleep(true);
  m_body_.setAwake(false);
}

void CageBlock::RegisterPhysics(PhysicsWorld& _world)
{
  Block::RegisterPhysics(_world);
  
  m_listener.m_cage_block_id = m_id_;
  _world.RegisterBox(m_id_, m_body_, m_box);
  m_listener_token = _world.GetEventDispatcher().Subscribe(m_listener);
}

void CageBlock::Draw()
{
  Block::Draw();
}
