#pragma once

template<typename T, int Capacity>
template<typename U, typename... Args>
EntityId ObjectPool<T, Capacity>::Create(Args&&... args)
{
  for (int i = 0; i < Capacity; ++i)
  {
    if (
      !m_objects[i] ||
      !m_objects[i]->is_occupied
    )
    {
      // Make new object
      Object<T>* object(new U(std::forward<Args>(args)...));
      
      // If and old object exists at index, transfer generation
      if (Object<T>* old_object = m_objects[i])
        object = old_object->generation;
      
      // Define a new EntityId
      EntityId id;
      id.slot = i;
      id.generation = object->generation;
      
      // Set final object in m_objects
      m_objects[i] = object;
      
      return id;
    }
  }
    
  return EntityId();
}

template<typename T, int Capacity>
T* ObjectPool<T, Capacity>::Get(EntityId _id)
{
  Object<T*> object = m_objects[_id.slot]; 
  if (_id.generation == object.generation)
    return object;
  return nullptr;
}

template <typename T, int Capacity>
std::vector<T*>& ObjectPool<T, Capacity>::GetObjects()
{
}

template <typename T, int Capacity>
void ObjectPool<T, Capacity>::Destroy(EntityId _id)
{
  Object<T*> object = m_objects[_id.slot];
  if (object.is_occupied)
  {
    object.is_occupied = false;
    ++object.generation;
    delete object.object;
  }
}

template <typename T, int Capacity>
void ObjectPool<T, Capacity>::Clear()
{
  for (int i = 0; i < Capacity; ++i)
  {
    EntityId id;
    id.slot = i;
    Destroy(id);
  }
}
