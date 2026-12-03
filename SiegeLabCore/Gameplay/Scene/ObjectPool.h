#pragma once
#include <cstdint>
#include <vector>

#include "EntityId.h"

template<typename T>
struct Object
{
  Object(T* _object) : object(_object) {}
  
  // The pointer of the object
  T* object;
  
  // Define if a value is occupied or not. Managed by Create and RequestDelete
  bool is_occupied = true;
  
  // Generations are incremented independently of the id of the objects.
  // If the generation's id is different from the object's id,
  // Then, slot is freed
  uint8_t generation = 0;
};

template <typename T, int Capacity>
class ObjectPool
{
public:
  ObjectPool() : m_objects(Capacity) {}

  // Create an object inside the object pool, fails if object pool is full
  template <typename U = T, typename... Args>
  EntityId Create(Args&&... _args);

  // Get an object from requested ID
  T* Get(EntityId _id);

  // Get all objects in the pool
  std::vector<Object<T>*>& GetObjects();
  
  // Destroy an object from requested ID
  void Destroy(EntityId _id);

  // Clear all objects in pool
  void Clear();

private:
  std::vector<Object<T>*> m_objects;
};

#include "ObjectPool.inl"
