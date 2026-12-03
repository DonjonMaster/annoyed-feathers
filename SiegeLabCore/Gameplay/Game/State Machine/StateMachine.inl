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
void FSM::StateMachine<ContextType>::Init(State* _initialState, ContextType& _context)
{
  m_currentState = _initialState;
  m_currentState->Enter(_context);
}

template<typename ContextType>
void FSM::StateMachine<ContextType>::Update(ContextType& _context)
{
  m_currentState->Execute(_context);

  auto next = m_currentState->TryGetNext(_context);

  if (next)
  {
    m_currentState->Exit(_context);
    m_currentState = next;
    m_currentState->Enter(_context);
  }
}