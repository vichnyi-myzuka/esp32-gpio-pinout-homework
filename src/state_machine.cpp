#include "state_machine.hpp"

StateMachine::StateMachine(uint8_t *states, size_t states_count, uint8_t *actions, size_t actions_count, Transition *transitions, size_t transitions_count)
    : states(states), states_count(states_count), actions(actions), actions_count(actions_count), transitions(transitions), transitions_count(transitions_count)
{
    current_state_ = this->states[0];
}

void StateMachine::run()
{
}

void StateMachine::action(uint8_t action)
{
    transition(action);
}

uint8_t StateMachine::current_state() const
{
    return current_state_;
}

void StateMachine::transition(uint8_t action)
{
    for (size_t i = 0; i < transitions_count; i++)
    {
        if (transitions[i].from() == current_state_ && transitions[i].action() == action)
        {
            current_state_ = transitions[i].to();
            return;
        }
    }
}