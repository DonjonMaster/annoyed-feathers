#include "TrajectoryPredictor.h"

#include <iostream>
#include <raymath.h>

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
  m_physics_world(SceneObjects::GetInstance()->GetPhysicsWorld()),
  m_event_dispatcher(SceneObjects::GetInstance()->GetPhysicsWorld().GetEventDispatcher())
{
}

void TrajectoryPredictor::Init()
{
  m_event_dispatcher.Subscribe(m_listener);
}

TrajectoryPrediction TrajectoryPredictor::PredictUntilFirstContact(
  const ShotSettings& _shot_settings)
{
  constexpr int MAX_STEPS = 64;
  constexpr float STEP_DURATION = 1.f / 60.f;
  
  // If last prediction is valid, return it, don't calculate another prediction
  if (CanGivePreviousPrediction(_shot_settings))
    return m_prediction;
  
  m_prediction.shot_settings = _shot_settings;
  m_prediction.positions.clear();
  m_prediction.end_with_collision = false;
  
  // Assign a projectile of the same kind for the `predictor_projectile`
  EntityId id;
  id.slot = 999;
  id.generation = 0;
  
  PhysicsWorld& physics_world = SceneObjects::GetInstance()->GetPhysicsWorld();
  Projectile* predictor_projectile = MakePredictorProjectile(_shot_settings);
  cyclone::RigidBody& predictor_body = predictor_projectile->GetBody();
  
  physics_world.RegisterSphere(id, 
    predictor_projectile->body_, predictor_projectile->sphere_);
  
  for (int i = 0; i < MAX_STEPS; ++i)
  {
    predictor_body.setAcceleration(cyclone::Vector3(0, -9.81, 0));
    predictor_body.integrate(STEP_DURATION);
    physics_world.Step(STEP_DURATION, false, false);
    
    m_prediction.positions.emplace_back(predictor_body.getPosition());
    
    if (m_listener.m_has_collided)
    {
      m_prediction.positions.emplace_back(m_listener.m_collision_point);
      m_listener.m_has_collided = false;
      break;
    }
  }
  
  m_physics_world.UnregisterObject(id);
  
  delete predictor_projectile;
  return m_prediction;
}

bool TrajectoryPredictor::CanGivePreviousPrediction(
  const ShotSettings& _shot_settings) const
{
  return  m_prediction.shot_settings.kind == _shot_settings.kind ||
    m_prediction.shot_settings.speed == _shot_settings.speed;
    // TODO: Check if direction is same
}

Projectile* TrajectoryPredictor::MakePredictorProjectile(const ShotSettings& _shot_settings)
{
  Projectile* predictor_projectile = nullptr;
  
  switch (_shot_settings.kind)
  {
  case ProjectileKind::kStandard:
    predictor_projectile = new StandardProjectile(); break;
  case ProjectileKind::kHeavy:
    predictor_projectile = new HeavyProjectile(); break;
  }
  
  predictor_projectile->ConfigurePhysics();
  
  cyclone::RigidBody& predictor_body = predictor_projectile->GetBody();
  
  predictor_body.setAwake(true);
  predictor_body.setPosition(_shot_settings.origin);
  predictor_body.setVelocity(_shot_settings.direction * _shot_settings.speed);
  
  return predictor_projectile;
}
