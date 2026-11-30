#pragma once
#include <vector>

#include "EntityId.h"
#include "ObjectPool.h"
#include "SiegeLabCore/Gameplay/Game/GameEntity.h"

class GameController;

class SceneObjects
{
public:
  template<typename T, typename... Args>
  EntityId CreateEntity(Args&&... _args);
  
  // Get a GameEntity from an EntityId
  GameEntity* Get(EntityId _id);

  // Request remove of an entity with corresponding EntityId
  void RequestRemove(EntityId _id);

  // Flush removals from pool
  void FlushRemovals();
  
  std::vector<GameEntity*>& GetGameEntities() { return m_pool.GetObjects(); }
  
private:
  ObjectPool<GameEntity, 32> m_pool;
  std::vector<EntityId> m_removals;
};

#include "SiegeLabCore/Gameplay/Game/GameController.h"

template <typename T, typename ... Args>
EntityId SceneObjects::CreateEntity(Args&&... _args)
{
  const EntityId id = m_pool.Create<T>(std::forward<Args>(_args)...);
    
  PhysicsWorld& pw = GameController::GetInstance()->GetPhysicsWorld();
    
  GameEntity* game_entity = Get(id);
  game_entity->m_id_ = id;
  game_entity->ConfigurePhysics();
  game_entity->RegisterPhysics(pw);
    
  return id;
}
