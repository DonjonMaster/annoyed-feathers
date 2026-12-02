#include <cmath>
#include <gtest/gtest.h>

#include "SiegeLabCore/Gameplay/Launcher/TrajectoryPredictor.h"

namespace
{
  void ExpectVectorNear(cyclone::Vector3 actual, cyclone::Vector3 expected, float tolerance)
  {
    EXPECT_NEAR(actual.x, expected.x, tolerance);
    EXPECT_NEAR(actual.y, expected.y, tolerance);
    EXPECT_NEAR(actual.z, expected.z, tolerance);
  }

  float Distance(cyclone::Vector3 a, cyclone::Vector3 b)
  {
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    const float dz = a.z - b.z;
    return std::sqrt(dx * dx + dy * dy + dz * dz);
  }
}

TEST(Trajectory, StartsAtLauncher)
{
  PhysicsWorld pw;
  TrajectoryPredictor predictor(pw);
  ShotSettings settings;

  settings.origin = {-8, 1, 0};
  settings.velocity = {10, 5, 0};
  settings.physics_settings = ProjectilePhysicsSettings(1, 0.2);

  const TrajectoryPrediction prediction =
    predictor.PredictUntilFirstContact(settings);

  ExpectVectorNear(prediction.positions[0], {-8, 1, 0}, 1e-4);
}

TEST(Trajectory, StopsAtFirstGroundContact)
{
  PhysicsWorld pw;
  cyclone::CollisionPlane ground;
  ground.direction = cyclone::Vector3(0, 1, 0);
  ground.offset = 0;
  pw.RegisterPlane(ground);
  
  TrajectoryPredictor predictor(pw);
  predictor.SetMaxSteps(600);
  predictor.SetGravity({ 0, 0, 0 });

  ShotSettings settings;
  settings.origin = {0, 1.51f, 0};
  settings.velocity = { 0, -1, 0 };
  settings.physics_settings = ProjectilePhysicsSettings(1, 0.5, 1, 1);

  const TrajectoryPrediction prediction =
    predictor.PredictUntilFirstContact(settings);
  
  ASSERT_TRUE(prediction.end_with_collision);
  EXPECT_NEAR(prediction.positions[61].y, 0.4933f, 0.005f);
  EXPECT_NEAR(prediction.contact_point.y, 0.f, 0.05f);
  EXPECT_GT(prediction.positions[60].y, 0.5f);
}

TEST(Trajectory, DoesNotModifyPhysicsState)
{
  PhysicsWorld pw;
  cyclone::RigidBody real_body;
  cyclone::CollisionSphere real_sphere;
  real_sphere.body = &real_body;
  real_sphere.radius = 0.28;
  real_body.setPosition(cyclone::Vector3(-8, 1, 0));
  real_body.setVelocity(cyclone::Vector3(12, 5, 0));
  
  EntityId id(0, 0);
  pw.RegisterSphere(id, real_body, real_sphere);
  const size_t old_count = pw.GetRegistrationCount();
  
  
  TrajectoryPredictor predictor(pw);
  predictor.SetMaxSteps(20);
  
  ShotSettings settings;
  settings.origin = { -8, 1, 0 };
  settings.velocity = { 12, 5, 0 };
  settings.physics_settings = ProjectilePhysicsSettings(1, 0.2);
  
  const TrajectoryPrediction prediction =
    predictor.PredictUntilFirstContact(settings);
  
  EXPECT_EQ(prediction.positions.size(), 21);
  EXPECT_EQ(pw.GetRegistrationCount(), old_count);
  EXPECT_EQ(pw.GetLastContactCount(), 0);
  ExpectVectorNear(real_body.getPosition(), { -8, 1, 0 }, 1e-4f);
  ExpectVectorNear(real_body.getVelocity(), { 12, 5, 0 }, 1e-4f);
}

TEST(Trajectory, StopAtNearestObstacle)
{
  PhysicsWorld pw;
  
  // Place ground in hypothetical PhysicsWorld
  cyclone::CollisionPlane ground;
  ground.direction = cyclone::Vector3(0, 1, 0);
  ground.offset = 0;
  pw.RegisterPlane(ground);
  
  // Place a fixed box
  cyclone::RigidBody box_body;
  cyclone::CollisionBox box;
  box.body = &box_body;
  box.halfSize = { 0.25, 0.25, 0.25 };
  box_body.setPosition(cyclone::Vector3(0, 1, 0));
  
  EntityId id(0, 0);
  pw.RegisterBox(id, box_body, box);
  
  // Make shot settings
  ShotSettings settings;
  settings.origin = { -2.03, 1, 0 };
  settings.velocity = { 3, 0, 0 };
  settings.physics_settings = ProjectilePhysicsSettings(1, 0.2, 1, 1);
  
  // Initialize trajectory predictor
  TrajectoryPredictor predictor(pw);
  predictor.SetGravity({ 0, 0, 0 });
  
  TrajectoryPrediction prediction =
    predictor.PredictUntilFirstContact(settings);
  
  std::cout << "end_with_collision=" << prediction.end_with_collision
            << " positions[32].x=" << prediction.positions[32].x
            << " positions.size()=" << prediction.positions.size() << '\n';
  
  EXPECT_TRUE(prediction.end_with_collision);
  EXPECT_EQ(prediction.positions.size(), 33);
  EXPECT_NEAR(prediction.positions[32].x, -0.43, 0.005);
}