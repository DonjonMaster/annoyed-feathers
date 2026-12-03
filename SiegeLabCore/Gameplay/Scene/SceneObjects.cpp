#include "SceneObjects.h"

#include "SiegeLabCore/Gameplay/Game/GameController.h"

PhysicsWorld& SceneObjects::CurrentPhysicsWorld()
{
  return GameController::GetInstance()->GetPhysicsWorld();
}

GameEntity* SceneObjects::Get(const EntityId _id)
{
  return m_pool.Get(_id);
}

void SceneObjects::RequestRemove(EntityId _id)
{
  for (const auto removal : m_removals)
    if (
      _id.slot == removal.slot &&
      _id.generation == removal.generation
    )
      return;
  m_removals.push_back(_id);
}

void SceneObjects::FlushRemovals()
{
  PhysicsWorld& pw = GameController::GetInstance()->GetPhysicsWorld();
  
  for (EntityId id : m_removals)
  {
    if (GameEntity* entity = Get(id))
    {
      pw.UnregisterObject(id);
      m_pool.Destroy(id);
    }
  }
  m_removals.clear();
}

void SceneObjects::Draw()
{
  for (const auto object : m_pool.GetObjects())
    if (object && object->is_occupied)
      object->object->Draw();
}
