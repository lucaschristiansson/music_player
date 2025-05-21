#include "App.h"

#include "ToneGenerator.h"
#include "Values.h"

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

Button button = initButton();
ToneGenerator toneGenerator = initToneGenerator();
Led led = initLed();
MusicPlayer musicPlayer = initMusicPlayer();
App app = initApp();
Serial sci0 = initSerial(SCI_PORT0, &app, reader);
SysIO sio = initSysIO(SIO_PORT0, &button, buttonReader);
Can can0 = initCan(CAN_PORT0, &app, receiver);

void printFm(char *format, int argument)
{
  // Print formatted string to SCI
  char buffer[128];
  snprintf(buffer, 128, format, argument);
  SCI_WRITE(&sci0, buffer);
}

void receiver(App *self, int unused)
{
  CANMsg msg;
  CAN_RECEIVE(&can0, &msg);
  canReceiver(&msg, musicPlayer.mode);
}

void reader(App *self, int c)
{
  switch (c)
  {
  case 't':
    self->buffer[self->index] = '\0'; // Terminate string

    canSender(&can0, CHANGE_TEMPO, self->buffer, self->index);
    if (musicPlayer.mode == CONDUCTOR)
    {
      int bpm = atoi(self->buffer); // Convert string to int

      if (SYNC(&musicPlayer, changeTempo, bpm))
        printFm("Changed Tempo: %d\n", bpm);
      else
        SCI_WRITE(&sci0, "Tempo out of range\n");
    }
    self->index = 0;
    break;

  case 'k':
    self->buffer[self->index] = '\0';

    canSender(&can0, CHANGE_KEY, self->buffer, self->index);
    if (musicPlayer.mode == CONDUCTOR)
    {
      int newKey = atoi(self->buffer);

      if (SYNC(&musicPlayer, changeKey, newKey))
      {
        printFm("Key: %d\n", newKey);
      }
      else
      {
        SCI_WRITE(&sci0, "Key out of range\n");
      }
    }
    self->index = 0;

    break;

  case 'w':
    canSender(&can0, CHANGE_VOLUME, "1", 1);
    if (musicPlayer.mode == CONDUCTOR)
    {
      if (SYNC(&toneGenerator, changeVolume, 1))
      {
        printFm("Volume: %d\n", toneGenerator.volume);
      }
      else
      {
        SCI_WRITE(&sci0, "Volume is at max.\n");
      }
    }
    break;

  case 's':
    canSender(&can0, CHANGE_VOLUME, "-1", 2);
    if (musicPlayer.mode == CONDUCTOR)
    {
      if (SYNC(&toneGenerator, changeVolume, -1))
      {
        printFm("Volume: %d\n", toneGenerator.volume);
      }
      else
      {
        SCI_WRITE(&sci0, "Volume is at min.\n");
      }
    }
    break;

  case 'm':
    canSender(&can0, TOGGLE_MUTE, "", 0);
    if (musicPlayer.mode == CONDUCTOR)
    {
      if (SYNC(&toneGenerator, toggleMute, 0))
      {
        SCI_WRITE(&sci0, "Volume is muted.\n");
      }
      else
      {
        printFm("Unmuted at volume: %d\n", toneGenerator.volume);
      }
    }
    break;

  case 'c':
    musicPlayer.mode = CONDUCTOR;
    SCI_WRITE(&sci0, "Connected as conductor\n");
    break;
  case 'v':
    musicPlayer.mode = MUSICIAN;
    SCI_WRITE(&sci0, "Connected as musician\n");
    break;

  case 'p':
    canSender(&can0, PLAY_MUSIC, "", 0);
    if (musicPlayer.mode == CONDUCTOR)
    {
      if (SYNC(&musicPlayer, startMusic, 0))
        SCI_WRITE(&sci0, "Music is now playing.\n");
      else
        SCI_WRITE(&sci0, "Music is already playing.\n");
    }
    break;
  case 'o':
    canSender(&can0, STOP_MUSIC, "", 0);

    if (musicPlayer.mode == CONDUCTOR)
    {
      if (SYNC(&musicPlayer, stopMusic, 0))
        SCI_WRITE(&sci0, "Music is now stopped.\n");
      else
        SCI_WRITE(&sci0, "Music is already stopped.\n");
    }
    break;
  default:
    if (!isdigit(c) && c != '-')
      return;
    printFm("Rcv: '%c'\n", c);

    if (self->index < sizeof(self->buffer) - 1)
    {
      self->buffer[self->index++] = c;
    }
    else
    {
      SCI_WRITE(&sci0, "Buffer overflow\n");
    }
    break;
  }
}

void startApp(App *self, int arg)
{
  CAN_INIT(&can0);
  SCI_INIT(&sci0);
  SIO_INIT(&sio);
  // Display initial settings/guide

  SCI_WRITE(&sci0, "\nVIKTOR'S USER GUIDE\n");
  SCI_WRITE(&sci0, "----------------------\n");
  SCI_WRITE(&sci0, "Press 'c' to connect as conductor.\n");
  SCI_WRITE(&sci0, "Press 'v' to connect as musician.\n");
  SCI_WRITE(&sci0, "Press: 'k' to enter key\n");
  SCI_WRITE(&sci0, "Press: 't' to enter tempo\n");
  SCI_WRITE(&sci0, "Press: 'p' to start music\n");
  SCI_WRITE(&sci0, "Press: 'o' to stop music\n");
  SCI_WRITE(&sci0, "Controls: 'w' increase volume, 's' decrease volume, 'm' toggle mute\n");
}

int main()
{
  INSTALL(&sci0, sci_interrupt, SCI_IRQ0);
  INSTALL(&can0, can_interrupt, CAN_IRQ0);
  INSTALL(&sio, sio_interrupt, SIO_IRQ0);
  TINYTIMBER(&app, startApp, 0);
  return 0;
}
