#pragma once
#include <vector>

#include "State.h"

namespace FSM
{
  template<typename ContextType>
  class StateMachine
  {
    using State = State<ContextType>;
    
  public:
    template<typename StateType>
    StateType* CreateState();
    
    void Init(State* m_initalState, ContextType m_context);
    void Update(ContextType m_context);
    
  private:
    std::vector<State*> m_states;
    State* m_currentState = nullptr;
  };
}

#include "StateMachine.inl"
