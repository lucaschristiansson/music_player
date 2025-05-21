#include "LED.h"
#include "App.h"

void setLedState(Led *self, int state)
{
  self->state = state;
}

void setLedPeriod(Led *self, int bpm)
{
  SIO_WRITE(&sio, ON);
  self->state = ON;

  self->blinkPeriod = 60000 / bpm;
  // Abort any pending blink to restart cleanly
  if (self->ledTickCall)
  {
    ABORT(self->ledTickCall);
    self->ledTickCall = NULL;
  }
}

void ledLoop(Led *self, int unused)
{

  if (self->state == DISABLED)
  {
    SIO_WRITE(&sio, 0);
    return;
  }
  else if (self->state == ON)
  {
    self->state = OFF;
    SIO_WRITE(&sio, OFF);
  }
  else
  {
    self->state = ON;
    SIO_WRITE(&sio, ON);
  }

  self->ledTickCall = SEND(MSEC(self->blinkPeriod / 2), MSEC(self->blinkPeriod), self, ledLoop, 0);
}
