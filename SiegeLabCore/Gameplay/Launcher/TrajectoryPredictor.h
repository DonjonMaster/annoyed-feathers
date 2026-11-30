#pragma once
#include <vector>

#include "ShotSettings.h"
#include "SiegeLabCore/Gameplay/Game/Projectiles/Projectile.h"
#include "SiegeLabCore/PhysicsWorld/CollisionEvents/ICollisionListener.h"

struct TrajectoryPrediction
{
  ShotSettings shot_settings;
  std::vector<cyclone::Vector3> positions;
  bool end_with_collision = false;
};

class TrajectoryPredictorListener : public ICollisionListener
{
public:
  void OnCollision(CollisionEvent _event) override;
  
  bool m_has_collided = false;
  cyclone::Vector3 m_collision_point;
};

class TrajectoryPredictor
{
public:
  TrajectoryPredictor();
  void Init();
  TrajectoryPrediction PredictUntilFirstContact(const ShotSettings& _shot_settings);
  
private:
  bool CanGivePreviousPrediction(const ShotSettings& _shot_settings) const;
  Projectile* MakePredictorProjectile(const ShotSettings& _shot_settings);
  
  TrajectoryPrediction m_prediction;
  TrajectoryPredictorListener m_listener;
  PhysicsWorld& m_physics_world;
  CollisionEventDispatcher& m_event_dispatcher;
};