#pragma once

template<typename T, int Capacity>
template<typename U, typename... Args>
EntityId ObjectPool<T, Capacity>::Create(Args&&... args)
{
  for (int i = 0; i < Capacity; ++i)
  {
    auto* slot = m_objects[i];
    
    if (!slot || !slot->is_occupied)
    {
      // Make new object
      T* object(new U(std::forward<Args>(args)...));
      
      // If slot is nothing, make a new object
      if (!slot)
      {
        slot = new Object<T>(object);
        m_objects[i] = slot;
      }
      
      // If was already something, simply update the values
      else
      {
        slot->object = object;
        slot->is_occupied = true;
      }
      
      // Define a new EntityId
      EntityId id;
      id.slot = i;
      id.generation = slot ? slot->generation : 0;
      
      // Set final object in m_objects
      slot->object = object;
      
      return id;
    }
  }
    
  return EntityId();
}

template<typename T, int Capacity>
T* ObjectPool<T, Capacity>::Get(EntityId _id)
{
  if (_id.slot < 0 || _id.slot >= Capacity)
    return nullptr;
  
  auto* slot = m_objects[_id.slot];
  
  if (
    !slot ||
    !slot->is_occupied ||
    slot->generation != _id.generation
  )
    return nullptr;

  return slot->object;
}

template <typename T, int Capacity>
std::vector<Object<T>*>& ObjectPool<T, Capacity>::GetObjects()
{
  return m_objects;
}

template <typename T, int Capacity>
void ObjectPool<T, Capacity>::Destroy(EntityId _id)
{
  if (_id.slot < 0 || _id.slot >= Capacity)
    return;
    
  auto slot = m_objects[_id.slot];
  
  if (
    !slot ||  
    !slot && slot->is_occupied ||
    slot->generation != _id.generation
  )
    return;
    
  delete slot->object;
  slot->object = nullptr;
  slot->is_occupied = false;
  ++slot->generation;
}

template <typename T, int Capacity>
void ObjectPool<T, Capacity>::Clear()
{
  for (int i = 0; i < Capacity; ++i)
  {
    EntityId id;
    id.slot = i;
    id.generation = m_objects[i]->generation;
    Destroy(id);
  }
}
