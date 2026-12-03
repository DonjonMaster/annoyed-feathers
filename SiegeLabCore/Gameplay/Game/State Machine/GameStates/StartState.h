#pragma once
#include "SiegeLabCore/Gameplay/Game/State Machine/GameContext.h"
#include "SiegeLabCore/Gameplay/Game/State Machine/State.h"

class StartState : public FSM::State<GameContext>
{
  void Enter(GameContext& _context) override
  {
  }
  
  void Render(GameContext& _context) override
  {
    DrawText("Press ENTER To Start",
      800 - MeasureText("Press ENTER To Start", 40) / 2,
      450, 40, WHITE);
  }
  
  void Exit(GameContext& _context) override
  {
  }
};