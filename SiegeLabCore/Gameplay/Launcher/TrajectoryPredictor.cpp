#include "TrajectoryPredictor.h"

#include <iostream>
#include <raylib.h>

#include "SiegeLabCore/Gameplay/Game/GameController.h"
#include "SiegeLabCore/Gameplay/Game/Projectiles/HeavyProjectile.h"
#include "SiegeLabCore/Gameplay/Game/Projectiles/Projectile.h"
#include "SiegeLabCore/Gameplay/Game/Projectiles/StandardProjectile.h"
#include "SiegeLabCore/Gameplay/Scene/SceneObjects.h"

void TrajectoryPredictorListener::OnCollision(CollisionEvent _event)
{
  if (_event.type == CollisionEventType::Enter)
  {
    m_has_collided = true;
    m_collision_point = _event.point;
  }
}

TrajectoryPredictor::TrajectoryPredictor() :
  TrajectoryPredictor(GameController::GetInstance()->GetPhysicsWorld())
{
}

TrajectoryPredictor::TrajectoryPredictor(PhysicsWorld& _physics_world) :
  m_physics_world(_physics_world),
  m_event_dispatcher(_physics_world.GetEventDispatcher()),
  m_listener_token(m_event_dispatcher.Subscribe(m_listener))
{
}

TrajectoryPredictor::~TrajectoryPredictor()
{
  m_event_dispatcher.Unsubscribe(m_listener_token);
}

TrajectoryPrediction TrajectoryPredictor::PredictUntilFirstContact(
  const ShotSettings& _shot_settings)
{
  
  // If last prediction is valid, return it, don't calculate another prediction
  if (CanGivePreviousPrediction(_shot_settings))
    return m_prediction;
  
  m_prediction.shot_settings = _shot_settings;
  m_prediction.positions.clear();
  m_prediction.end_with_collision = false;
  
  m_listener.m_has_collided = false;
  
  // Assign a projectile of the same kind for the `predictor_projectile`
  const auto ghost_body = MakeGhostBody(_shot_settings);
  const EntityId prediction_id(999, 0);
  
  m_physics_world.RegisterSphere(prediction_id, 
    *ghost_body->body, *ghost_body);
  
  // Push initial position
  m_prediction.positions.emplace_back(ghost_body->body->getPosition());
  
  for (int i = 0; i < m_max_steps; ++i)
  {
    ghost_body->body->integrate(m_step_interval);
    m_physics_world.Step(m_step_interval, false, false);
    m_prediction.positions.emplace_back(ghost_body->body->getPosition());
    
    if (m_listener.m_has_collided)
    {
      m_prediction.contact_point = m_listener.m_collision_point;;
      m_prediction.end_with_collision = true;
      break;
    }
  }
  
  m_physics_world.UnregisterObject(prediction_id);
  
  delete ghost_body->body;
  delete ghost_body;
  
  return m_prediction;
}

void TrajectoryPredictor::SetMaxSteps(int _max_steps)
{
  m_max_steps = _max_steps;
}

void TrajectoryPredictor::SetGravity(cyclone::Vector3 _gravity)
{
  m_gravity = _gravity;
}

bool TrajectoryPredictor::CanGivePreviousPrediction(
  const ShotSettings& _shot_settings) const
{
  return
    m_prediction.shot_settings.physics_settings.radius == _shot_settings.physics_settings.radius &&
    m_prediction.shot_settings.physics_settings.mass == _shot_settings.physics_settings.mass &&
    m_prediction.shot_settings.velocity == _shot_settings.velocity;
    // TODO: Check if direction is same
}

cyclone::CollisionSphere* TrajectoryPredictor::MakeGhostBody(const ShotSettings& _shot_settings)
{
  const auto body = new cyclone::RigidBody();
  const auto sphere = new cyclone::CollisionSphere();
  
  sphere->body = body;
  sphere->radius = _shot_settings.physics_settings.radius;
  
  body->setMass(_shot_settings.physics_settings.mass);
  body->setPosition(_shot_settings.origin);
  body->setVelocity(_shot_settings.velocity);
  body->setAcceleration(m_gravity);
  body->setDamping(
    _shot_settings.physics_settings.linear_damping,
    _shot_settings.physics_settings.angular_damping
  );
  body->setCanSleep(true);
  body->setAwake(true);
  
  return sphere;
}