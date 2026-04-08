#pragma once
#include <stdint.h>

class Transition
{
public:
    Transition(uint8_t from, uint8_t action, uint8_t to);

    uint8_t from() const;
    uint8_t action() const;
    uint8_t to() const;

private:
    uint8_t from_;
    uint8_t action_;
    uint8_t to_;
};