#pragma once
#include <array>
#include <cstdint>
#include <functional>
#include <vector>

#include "PhysicsRegistration.h"
#include "CollisionEvents/CollisionEventDispatcher.h"
#include "CollisionEvents/CollisionEventGenerator.h"
#include "Cyclone/include/collide_fine.h"
#include "SiegeLabCore/Gameplay/Scene/EntityId.h"

class PhysicsWorld
{
public:
  PhysicsWorld();
  
  void RegisterSphere(EntityId id, cyclone::RigidBody& body,
                      cyclone::CollisionSphere& sphere);
  void RegisterBox(EntityId id, cyclone::RigidBody& body,
                   cyclone::CollisionBox& box);
  void RegisterPlane(cyclone::CollisionPlane plane);
  void UnregisterObject(EntityId id);
  std::size_t RegisteredObjectCount() const { return registrations_.size(); }
  unsigned LastContactCount() const { return lastContactCount_; }
  const std::vector<ContactSnapshot>& LastContactSnapshots() const
  {
    return snapshots_;
  }
  void SetContactMaterial(float friction, float restitution);
  void SetResolverIterations(unsigned velocityIterations,
                             unsigned positionIterations);
  cyclone::CollisionData createCollisionData();
  void Step(float dt, bool _integrates = true, bool _resolve = true);
  void Reset();
  
  CollisionEventDispatcher& GetEventDispatcher() { return eventDispatcher_; }
  size_t GetRegistrationCount() const { return registrations_.size(); }
  size_t GetLastContactCount() const { return snapshots_.size(); }
  
private:
  void GameEntitiesCollisions(cyclone::CollisionData& data, bool& coverageComplete);
  void PlanesCollisions(cyclone::CollisionData& data, bool& coverageComplete);
  void AfterContact();
  void BeforeContact();
  void Integrate(float dt);
  
  void CopyPreparedContacts(const cyclone::Contact* contacts, unsigned count);
  
  bool TryGetEndpoint(cyclone::RigidBody* body, 
    CollisionEndpoint& result) const;
  
  std::vector<PhysicsRegistration> registrations_;
  std::vector<cyclone::CollisionPlane> planes_;
  
  // Contacts
  std::vector<ContactSnapshot> snapshots_;
  unsigned lastContactCount_ = 0;
  std::uint64_t stepIndex_ = 0;
  float friction_ = 0.8f;
  float restitution_ = 0.0f;
  CollisionEventGenerator eventGenerator_;
  CollisionEventDispatcher eventDispatcher_;

  
  static const unsigned MaxContacts = 1024;
  
  std::array<cyclone::Contact, MaxContacts> contactBuffer_{};
  cyclone::ContactResolver resolver_ = cyclone::ContactResolver(4u);
};
