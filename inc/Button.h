#ifndef BUTTON_H
#define BUTTON_H

#include "TinyTimber.h"
#include <stdbool.h>

// Represents the possible states of a button: pressed or released
typedef enum {
  BUTTON_PRESSED = 0,
  BUTTON_RELEASED,
} ButtonState;

// Represents the mode of the button: single press or hold
typedef enum { BUTTON_PRESS, BUTTON_HOLD } ButtonMode;

// Macro to initialize a Button struct with default values
#define initButton() { initObject(), BUTTON_PRESS, {}, 0, 0, NULL , initTimer(), initTimer(), initTimer() }

// Struct representing a Button with various properties for state and timing
typedef struct {
  Object super;           

  ButtonMode mode;         // Current mode: press or hold

  int burst[3];            
  int burstLength;         

  bool isFirstRelease;     // Flag to indicate if this is the first release after a press

  Msg holdCall;            // Message to send/call when button is held

  Timer lastButtonPress;  
  Timer lastRelease;       
  Timer heldTimer;      
} Button;


// Reads the current state of the button and updates internal state accordingly
void buttonReader(Button *self, int unused);

// Called when the button has been held for a certain duration
void buttonWasHeld(Button *self, int unused);

// Called when the button has been released
void buttonWasReleased(Button *self);

// Calculates the average time between bursts (e.g., for double/triple click detection)
int calculateBurstAverage(Button *self);

// Resets the burst timing array and related state
void resetBurst(Button *self);

#endif
