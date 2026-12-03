#pragma once

struct EntityId
{
  EntityId() = default;
  EntityId(const int _slot, const int _generation) :
    slot(_slot), generation(_generation) {}
  
  int slot = -1;
  int generation = -1;
  
  // Check if EntityId has been created successfully
  bool IsValid() const { return slot >= 0 && generation >= 0; }
  
  bool operator!=(const EntityId& _other) const
  {
    return slot != _other.slot || generation != _other.generation;
  }
};
