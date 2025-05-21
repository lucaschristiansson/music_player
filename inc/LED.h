#ifndef LED_H
#define LED_H

#include "TinyTimber.h"
#include "Values.h"

typedef enum {
  DISABLED = -1,
  OFF,
  ON,
} LedState;

typedef struct {
  Object super;

  int blinkPeriod;

  LedState state;

  Msg ledTickCall;
} Led;

#define initLed() { initObject(), 60000 / (DEFAULT_BPM), DISABLED, NULL }

void setLedState(Led *self, int state);
void setLedPeriod(Led *self, int period);

void ledLoop(Led *self, int unused);

#endif