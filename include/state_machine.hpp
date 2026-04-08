#pragma once

#include <stddef.h>
#include <stdint.h>
#include "transition.hpp"

class StateMachine
{
public:
    StateMachine(uint8_t *states, size_t states_count, uint8_t *actions, size_t actions_count, Transition *transitions, size_t transitions_count);
    void run();
    void action(uint8_t action);
    uint8_t current_state() const;

private:
    uint8_t current_state_;

    uint8_t *states;
    size_t states_count;

    uint8_t *actions;
    size_t actions_count;

    Transition *transitions;
    size_t transitions_count;

    void transition(uint8_t action);
};