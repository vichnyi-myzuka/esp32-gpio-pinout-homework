#pragma once
#include <stdint.h>
#include <Arduino.h>

class Button
{
public:
    Button(uint8_t pin, bool active_low = false);
    void begin();
    void update();
    bool just_pressed();

private:
    uint8_t pin_;
    bool active_low_;
    bool raw_state_;
    bool state_;
    bool last_state_;
    unsigned long last_bounce_time_;
};