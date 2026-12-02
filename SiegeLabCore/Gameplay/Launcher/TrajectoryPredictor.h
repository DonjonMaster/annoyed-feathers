#pragma once
#include <vector>

#include "ShotSettings.h"
#include "SiegeLabCore/Gameplay/Game/Projectiles/Projectile.h"
#include "SiegeLabCore/PhysicsWorld/CollisionEvents/ICollisionListener.h"

struct TrajectoryPrediction
{
  bool is_valid = false;
  ShotSettings shot_settings;
  std::vector<cyclone::Vector3> positions;
  cyclone::Vector3 contact_point;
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
  TrajectoryPredictor(PhysicsWorld& _physics_world);
  ~TrajectoryPredictor();
  
  // Make a prediction until first projectile's contact
  TrajectoryPrediction PredictUntilFirstContact(const ShotSettings& _shot_settings);
  
  // Set maximum steps the predictor will handle 
  void SetMaxSteps(int _max_steps);
  
  // Set the gravity value with a cyclone::vector3
  void SetGravity(cyclone::Vector3 _gravity);
  
private:
  bool CanGivePreviousPrediction(const ShotSettings& _shot_settings) const;
  cyclone::CollisionSphere* MakeGhostBody(const ShotSettings& _shot_settings);
  
  PhysicsWorld& m_physics_world;
  TrajectoryPrediction m_prediction;
  TrajectoryPredictorListener m_listener;
  CollisionEventDispatcher& m_event_dispatcher;
  uint64_t m_listener_token;
  
  int m_max_steps = 64;
  float m_step_interval = 1.f / 60.f;
  cyclone::Vector3 m_gravity = cyclone::Vector3(0, -9.81, 0);
};