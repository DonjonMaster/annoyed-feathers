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
    
    void Init(State* _initial_state, ContextType& _context);
    void Update(ContextType& _context, float _dt);
    void Render(ContextType& _context);
    
  private:
    std::vector<State*> m_states;
    State* m_current_state = nullptr;
  };
}

#include "StateMachine.inl"
