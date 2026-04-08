#include "button.hpp"

namespace
{
    constexpr unsigned long DEBOUNCE_MS = 30;
}

Button::Button(uint8_t pin, bool active_low)
    : pin_(pin),
      active_low_(active_low),
      raw_state_(false),
      state_(false),
      last_state_(false),
      last_bounce_time_(0)
{
}

void Button::begin()
{
    bool raw = digitalRead(pin_);
    raw_state_ = active_low_ ? !raw : raw;
    state_ = raw_state_;
    last_state_ = state_;
    last_bounce_time_ = millis();
}

void Button::update()
{
    last_state_ = state_;
    bool raw = digitalRead(pin_);
    bool logical_state = active_low_ ? !raw : raw;

    if (logical_state != raw_state_)
    {
        raw_state_ = logical_state;
        last_bounce_time_ = millis();
    }

    if ((millis() - last_bounce_time_) >= DEBOUNCE_MS)
    {
        state_ = raw_state_;
    }
}

bool Button::just_pressed()
{
    return state_ && !last_state_;
}