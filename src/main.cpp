#include <Arduino.h>
#include "button.hpp"
#include "state_machine.hpp"

constexpr uint8_t MAIN_BUTTON_PIN = 4;
constexpr uint8_t SECONDARY_BUTTON_PIN = 0;
constexpr uint8_t LEFT_LED_PIN = 5;
constexpr uint8_t RIGHT_LED_PIN = 6;

enum : uint8_t
{
  MODE_FIRST = 1,
  MODE_SECOND = 2,
  MODE_BOTH_BUTTONS_PRESSED = 3
};

enum : uint8_t
{
  ACTION_MAIN_BUTTON = 1,
  ACTION_SECONDARY_BUTTON = 2,
  ACTION_BOTH_BUTTONS_PRESSED = 3
};

uint8_t states[] = {MODE_FIRST, MODE_SECOND, MODE_BOTH_BUTTONS_PRESSED};
uint8_t actions[] = {ACTION_MAIN_BUTTON, ACTION_SECONDARY_BUTTON, ACTION_BOTH_BUTTONS_PRESSED};
Transition transitions[] = {
    Transition(MODE_FIRST, ACTION_SECONDARY_BUTTON, MODE_SECOND),
    Transition(MODE_SECOND, ACTION_MAIN_BUTTON, MODE_FIRST),
    Transition(MODE_FIRST, ACTION_BOTH_BUTTONS_PRESSED, MODE_BOTH_BUTTONS_PRESSED),
    Transition(MODE_SECOND, ACTION_BOTH_BUTTONS_PRESSED, MODE_BOTH_BUTTONS_PRESSED),
    Transition(MODE_BOTH_BUTTONS_PRESSED, ACTION_MAIN_BUTTON, MODE_FIRST),
    Transition(MODE_BOTH_BUTTONS_PRESSED, ACTION_SECONDARY_BUTTON, MODE_SECOND),
};
StateMachine machine(states, 2, actions, 2, transitions, 6);
Button main_button(MAIN_BUTTON_PIN, false);
Button secondary_button(SECONDARY_BUTTON_PIN, true);

void setup()
{
  Serial.begin(115200);
  pinMode(MAIN_BUTTON_PIN, INPUT_PULLDOWN);
  pinMode(SECONDARY_BUTTON_PIN, INPUT_PULLUP);
  pinMode(LEFT_LED_PIN, OUTPUT);
  pinMode(RIGHT_LED_PIN, OUTPUT);
  main_button.begin();
  secondary_button.begin();
}

void play_first_mode()
{
  digitalWrite(LEFT_LED_PIN, HIGH);
  digitalWrite(RIGHT_LED_PIN, HIGH);
  delay(200);
  digitalWrite(LEFT_LED_PIN, LOW);
  digitalWrite(RIGHT_LED_PIN, LOW);
  delay(200);
}

void play_second_mode()
{
  digitalWrite(LEFT_LED_PIN, HIGH);
  digitalWrite(RIGHT_LED_PIN, HIGH);
  delay(400);
  digitalWrite(LEFT_LED_PIN, LOW);
  digitalWrite(RIGHT_LED_PIN, LOW);
  delay(400);
}

void play_both_buttons_pressed_mode()
{
  digitalWrite(LEFT_LED_PIN, HIGH);
  digitalWrite(RIGHT_LED_PIN, LOW);
  delay(100);
  digitalWrite(LEFT_LED_PIN, LOW);
  digitalWrite(RIGHT_LED_PIN, HIGH);
  delay(100);
}

void loop()
{
  main_button.update();
  secondary_button.update();

  bool main_button_pressed = main_button.just_pressed();
  bool secondary_button_pressed = secondary_button.just_pressed();

  if (main_button_pressed && !secondary_button_pressed)
  {
    Serial.println("Playing first mode");
    machine.action(ACTION_MAIN_BUTTON);
  }
  else if (secondary_button_pressed && !main_button_pressed)
  {
    Serial.println("Playing second mode");
    machine.action(ACTION_SECONDARY_BUTTON);
  }
  else if (main_button_pressed && secondary_button_pressed)
  {
    Serial.println("Playing both buttons pressed mode");
    machine.action(ACTION_BOTH_BUTTONS_PRESSED);
  }

  if (machine.current_state() == MODE_FIRST)
  {
    play_first_mode();
  }
  else if (machine.current_state() == MODE_SECOND)
  {

    play_second_mode();
  }
  else if (machine.current_state() == MODE_BOTH_BUTTONS_PRESSED)
  {
    play_both_buttons_pressed_mode();
  }
}