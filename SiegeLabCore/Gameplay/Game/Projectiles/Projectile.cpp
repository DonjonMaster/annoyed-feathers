#include "Projectile.h"

#include <raylib.h>

#include "SiegeLabCore/Gameplay/Game/GameController.h"

void ProjectileListener::OnCollision(CollisionEvent _event)
{
  if (_event.idA != m_entity_id && _event.idB != m_entity_id)
    return;
    
  if (_event.type == CollisionEventType::Enter)
  {
    GameController::GetInstance()->GetSceneObjects().RequestRemove(m_entity_id);
    m_collision_point = _event.point;
  }
}

Projectile::Projectile(ProjectilePhysicsSettings _physics_settings) :
  m_physics_settings(_physics_settings)
{
  m_sphere.body = &GetBody();
  m_sphere.offset = cyclone::Matrix4();
}

Projectile::~Projectile()
{
  if (m_listener_token != std::numeric_limits<uint64_t>::max())
  {
    PhysicsWorld& pw = GameController::GetInstance()->GetPhysicsWorld();
    pw.GetEventDispatcher().Unsubscribe(m_listener_token);
  }
}

void Projectile::Fire(ShotSettings _settings)
{
  m_body.setPosition(_settings.origin);
  m_body.setVelocity(_settings.velocity);
  m_body.setAcceleration(cyclone::Vector3{0, -9.81, 0});
}

void Projectile::RegisterPhysics(PhysicsWorld& _world)
{
  m_listener.m_entity_id = m_id_;
  _world.RegisterSphere(m_id_, m_body, m_sphere);
  m_listener_token = _world.GetEventDispatcher().Subscribe(m_listener);
}

void Projectile::Draw()
{
  cyclone::Vector3 pos = m_body.getPosition();
  DrawSphere(Vector3(pos.x, pos.y, pos.z), m_sphere.radius, RED);
}
