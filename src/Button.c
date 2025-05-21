#include "TinyTimber.h"
#include "Values.h"
#include "MusicPlayer.h"
#include "App.h"
#include "sioTinyTimber.h"

#include "App.h"
#include "Button.h"
#include <stdlib.h>

// Main button event handler, called when button state changes
void buttonReader(Button *self, int unused) {
  int buttonState = SIO_READ(&sio); // Read current button state

  // Calculate time since last button press (in 10ms units)
  const int timeSinceLastActivation = T_SAMPLE(&(self->lastButtonPress)) / 100;

  if (buttonState == BUTTON_PRESSED) { // Button is pressed
    // Debounce: Ignore if pressed too soon after last press
    if (timeSinceLastActivation < 100) {
      SCI_WRITE(&sio, "Contact bounce detected, ignoring activation.\n");
      return;
    }

    T_RESET(&(self->lastButtonPress)); // Reset press timer

    SCI_WRITE(&sio, "Button pressed.\n");

    self->mode = BUTTON_PRESS; // Set mode to press

    SIO_TRIG(&sio, BUTTON_RELEASED); // Prepare to detect release

    // Cancel any pending hold action
    if (self->holdCall) {
      ABORT(self->holdCall);
      self->holdCall = NULL;
    }

    // Schedule hold detection after 1 second
    self->holdCall = AFTER(SEC(1), self, buttonWasHeld, 0);
  } else { // Button is released
    SCI_WRITE(&sio, "Button released.\n");

    SIO_TRIG(&sio, BUTTON_PRESSED); // Prepare to detect next press

    if (self->mode == BUTTON_HOLD) { // If in hold mode
      // Calculate how long button was held (in seconds)
      const int heldFor = SEC_OF(T_SAMPLE((&(self->heldTimer)))) + 1;

      printFm("Button was held for %d seconds after initiating press-and-hold mode.\n", heldFor);

      if (heldFor >= 2) {
        // If held long enough, reset tempo to default
        bool changed = SYNC(&musicPlayer, changeTempoUncensored, DEFAULT_BPM);

        if (changed) {
          printFm("Tempo changed to %d BPM (Default).\n", DEFAULT_BPM);
        }
      } else {
        // If not held long enough, reset burst buffer
        resetBurst(self);
      }

      self->holdCall = NULL;
    } else {
      // Handle normal button release (for burst/tempo tap)
      buttonWasReleased(self);

      // Cancel any pending hold action
      if (self->holdCall) {
        ABORT(self->holdCall);
        self->holdCall = NULL;
      }
    }
  }
}

// Called when button has been held for 1 second
void buttonWasHeld(Button *self, int unused) {
  self->mode = BUTTON_HOLD; // Enter hold mode

  // Cancel any burst processing
  resetBurst(self);

  SCI_WRITE(&sci0, "Button held for 1 second - entering hold mode.\n");
  T_RESET(&(self->heldTimer)); // Start hold timer
}

// Called on each button release (for burst/tempo tap)
void buttonWasReleased(Button *self) {
  if (!self->isFirstRelease) {
    // First release: start burst mode
    self->isFirstRelease = true;
    T_RESET(&(self->lastRelease));
    SCI_WRITE(&sci0, "Initiated tempo burst mode.\n");
    return;
  }

  // Prevent buffer overflow
  if (self->burstLength >= 3) {
    SCI_WRITE(&sci0, "Too many bursts, resetting.\n");
    resetBurst(self);
    return;
  }

  // Calculate interval since last release (in 10ms units)
  int newBurst = (T_SAMPLE(&(self->lastRelease))) / 100;

  // Guard against invalid timer values
  if (newBurst < 0 || newBurst > 10000) {
    SCI_WRITE(&sci0, "Invalid burst time, resetting.\n");
    resetBurst(self);
    return;
  }

  if (self->burstLength > 0) {
    // Check if new interval is similar to previous (for consistency)
    const int firstBurst = self->burst[0];

    if (abs(firstBurst - newBurst) > 100) {
      printFm("Burst is not compatible with %dms gap.\n", abs(firstBurst - newBurst));
      resetBurst(self);
      return;
    }
  }

  // Store new interval in burst buffer
  self->burst[self->burstLength++] = newBurst;

  printFm("Interval added to buffer: %d\n", newBurst);

  if (self->burstLength == 3) {
    // Buffer full: calculate average and set tempo
    SCI_WRITE(&sio, "Burst buffer is full.\n");

    const int burstAverage = calculateBurstAverage(self);

    const int burstBpm = 60000 / burstAverage; // Convert ms interval to BPM

    printFm("Set Tempo to %d BPM\n", burstBpm);

    bool changed = SYNC(&musicPlayer, changeTempoUncensored, burstBpm);

    if (changed) {
      printFm("Tempo is now %d BPM.\n", burstBpm);
    } else {
      SCI_WRITE(&sci0, "Tempo is out of range\n");
    }

    resetBurst(self);

    return;
  }

  T_RESET(&(self->lastRelease)); // Reset release timer for next interval
}

// Resets burst buffer and related state
void resetBurst(Button *self) {
  self->burstLength = 0;
  self->isFirstRelease = false;

  T_RESET(&(self->lastRelease));
}

// Calculates average interval from burst buffer
int calculateBurstAverage(Button *self) {
  if (self->burstLength == 0) {
    return 0;  // Prevent division by zero
  }

  int sum = 0;
  for (int burstIndex = 0; burstIndex < self->burstLength; burstIndex++) {
    sum += self->burst[burstIndex];
  }

  return sum / self->burstLength;
}
