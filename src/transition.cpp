#include "transition.hpp"

Transition::Transition(uint8_t from, uint8_t action, uint8_t to)
    : from_(from), action_(action), to_(to) {}

uint8_t Transition::from() const
{
    return from_;
}

uint8_t Transition::action() const
{
    return action_;
}

uint8_t Transition::to() const
{
    return to_;
}