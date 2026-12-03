#include <cmath>

#include <gtest/gtest.h>

#include "SiegeLabCore/Gameplay/Camera/OrbitCamera.h"
#include "SiegeLabCore/Gameplay/Input/InputController.h"
#include "SiegeLabCore/Gameplay/Launcher/Launcher.h"
#include "SiegeLabCore/Gameplay/Launcher/ShotSettings.h"

namespace
{
  void ExpectVectorNear(cyclone::Vector3 actual, cyclone::Vector3 expected,
                        float tolerance)
  {
    EXPECT_NEAR(actual.x, expected.x, tolerance);
    EXPECT_NEAR(actual.y, expected.y, tolerance);
    EXPECT_NEAR(actual.z, expected.z, tolerance);
  }

  float Magnitude(cyclone::Vector3 vector)
  {
    return std::sqrt(vector.x * vector.x + vector.y * vector.y +
                     vector.z * vector.z);
  }
}

TEST(Launcher, ZeroAzimuthHasNoZComponent)
{
  Launcher launcher;
  launcher.SetYaw(0.f);
  launcher.SetPitch(30.f);
  
  ShotSettings shot_settings = launcher.GetShotSettings();
  ExpectVectorNear(shot_settings.velocity,
      { 10.3923f, 6.0f, 0.0f }, 1e-3f);
  EXPECT_NEAR(shot_settings.velocity.z, 0.f, 1e-3f);
}

TEST(Launcher, DirectionIsNormalized)
{
  Launcher launcher;
  
  launcher.SetYaw(30.f);
  launcher.SetPitch(30.f);
  EXPECT_NEAR(Magnitude(launcher.GetShotSettings().velocity),
              launcher.GetSpeed(), 1e-4f);
  
  launcher.SetYaw(-30.f);
  launcher.SetPitch(45.f);
  EXPECT_NEAR(Magnitude(launcher.GetShotSettings().velocity),
              launcher.GetSpeed(), 1e-4f);
}

TEST(Launcher, ParametersAreClamped)
{
  Launcher launcher;
  launcher.SetYaw(45.f);
  launcher.SetPitch(-10.f);
  launcher.SetSpeed(30);
  
  EXPECT_EQ(launcher.GetYaw(), 30.f);
  EXPECT_EQ(launcher.GetPitch(), 5.f);
  EXPECT_EQ(launcher.GetSpeed(), 22);
}

TEST(Launcher, AimIsIndependantFromCamera)
{
  Launcher launcher;
  OrbitCamera camera;
  
  launcher.SetYaw(20.f);
  launcher.SetPitch(30.f);
  const ShotSettings before_camera_move = launcher.GetShotSettings();

  InputSnapshot input;
  input.buttons.set(static_cast<std::size_t>(InputButton::kYawRight));
  camera.Update(input, 1.f);

  const ShotSettings after_camera_move = launcher.GetShotSettings();
  ExpectVectorNear(after_camera_move.origin, before_camera_move.origin, 1e-6f);
  ExpectVectorNear(after_camera_move.velocity, before_camera_move.velocity, 1e-6f);
}

TEST(Launcher, SelectsConcreteProjectileKind)
{
  Launcher launcher;

  InputSnapshot select_heavy;
  select_heavy.pressed_buttons.set(
    static_cast<std::size_t>(InputButton::kLauncherSelectKindHeavy));
  launcher.Aim(select_heavy);
  EXPECT_EQ(launcher.GetShotSettings().kind, ShotSettings::kHeavy);

  InputSnapshot select_standard;
  select_standard.pressed_buttons.set(
    static_cast<std::size_t>(InputButton::kLauncherSelectKindStandard));
  launcher.Aim(select_standard);
  EXPECT_EQ(launcher.GetShotSettings().kind, ShotSettings::kStandard);
}