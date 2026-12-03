#pragma once
#include "SiegeLabCore/Gameplay/Game/State Machine/GameContext.h"
#include "SiegeLabCore/Gameplay/Game/State Machine/State.h"

class StartState : public FSM::State<GameContext>
{
  void Enter(GameContext& _context) override
  {
    if (_context.m_input_snapshot.IsPressed(InputButton::kFire))
    {
      
    }
  }
  
  void Exit(GameContext& _context) override
  {
    
  }
};