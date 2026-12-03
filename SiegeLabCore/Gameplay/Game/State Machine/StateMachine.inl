#pragma once

template<typename ContextType>
template<typename StateType>
StateType* FSM::StateMachine<ContextType>::CreateState()
{
  StateType* state = new StateType();
  m_states.push_back(state);

  return state;
}

template<typename ContextType>
void FSM::StateMachine<ContextType>::Init(State* _initial_state, ContextType& _context)
{
  m_current_state = _initial_state;
  m_current_state->Enter(_context);
}

template<typename ContextType>
void FSM::StateMachine<ContextType>::Update(ContextType& _context, const float _dt)
{
  m_current_state->Execute(_context, _dt);

  auto next = m_current_state->TryGetNext(_context);

  if (next)
  {
    m_current_state->Exit(_context);
    m_current_state = next;
    m_current_state->Enter(_context);
  }
}

template <typename ContextType>
void FSM::StateMachine<ContextType>::Render(ContextType& _context)
{
  m_current_state->Render(_context);
}
