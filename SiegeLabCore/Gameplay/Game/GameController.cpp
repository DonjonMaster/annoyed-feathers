#include "GameController.h"

#include <raylib.h>

#include "State Machine/GameStates/StartState.h"
#include "State Machine/GameStates/PlayingState.h"
#include "State Machine/GameStates/GameOverState.h"

GameController* GameController::m_instance = nullptr;
namespace 
{
  const float kFixedDt = 1.0f / 60.0f;
  const float kMaxFrameDt = 0.25f;
}

GameController::GameController() : m_context(GameContext())
{
}

void GameController::Init()
{
  m_state_machine = new FSM::StateMachine<GameContext>;
  
  StartState* start_state = m_state_machine->CreateState<StartState>();
  PlayingState* playing_state = m_state_machine->CreateState<PlayingState>();
  GameOverState* game_over_state = m_state_machine->CreateState<GameOverState>();
  
  start_state->AddTransition(
    [&](GameContext _context)
    { return m_context.m_input_snapshot.IsDown(InputButton::kFire); },
    playing_state
  );
  
  game_over_state->AddTransition(
    [&](GameContext _context)
    { return m_context.m_input_snapshot.IsDown(InputButton::kFire); },
    start_state
  );
  
  m_state_machine->Init(start_state, m_context);
}

void GameController::Destroy()
{
  delete m_state_machine;
}

void GameController::Run()
{
  float accumulator = 0.0f;

  while (!WindowShouldClose())
  {
    const float dt = std::ranges::min(GetFrameTime(), kMaxFrameDt);
    
    ProcessInput();
    
    accumulator += dt;
    
    while (accumulator >= kFixedDt)
    {
      FixedTick(kFixedDt);
      accumulator -= kFixedDt;
    }
    
    // Once simulation is completely updated, render everything
    Render();
  }
}

void GameController::ProcessInput()
{
  const InputBitset pending = m_context.m_input_snapshot.pressed_buttons;
  m_context.m_input_snapshot = m_context.m_input_controller.Capture();
  m_context.m_input_snapshot.pressed_buttons |= pending;
}

void GameController::FixedTick(const float _dt)
{
  m_state_machine->Update(m_context, _dt);
  m_context.m_input_snapshot.pressed_buttons.reset();
}

void GameController::Render()
{
  BeginDrawing();
  ClearBackground(BLACK);
  m_state_machine->Render(m_context);
  EndDrawing();
}

void GameController::Restart()
{
}
