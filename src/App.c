

#include "App.h"

#include "ToneGenerator.h"
#include "Values.h"
#include "MusicPlayer.h"
#include "canTinyTimber.h"
#include "sciTinyTimber.h"

#include <stdio.h>
#include <stdlib.h>

App app = initApp();
MusicPlayer music_player = initMusicPlayer();
ToneGenerator tone_generator = initToneGenerator();

Can can0 = initCan(CAN_PORT0, &app, receiver);
Serial sci0 = initSerial(SCI_PORT0, &app, reader);

void receiver(App *self, int unused)
{
  CANMsg msg;
  CAN_RECEIVE(&can0, &msg);
  SCI_WRITE(&sci0, "Can msg received: ");
  SCI_WRITE(&sci0, msg.buff);
}

void print_str(char *string)
{
  char buffer[128];
  snprintf(buffer, 128, "%s", string);
  SCI_WRITE(&sci0, buffer);
}

void print_fm(char *format, int arg)
{
  char buffer[128];
  snprintf(buffer, 128, format, arg);
  SCI_WRITE(&sci0, buffer);
}

void reader(App *self, int c)
{
  print_fm("Rcv: '%c'\n", c);
  switch (c)
  {
  case 't':
    self->buffer[self->index] = '\0'; // Terminate string

    int bpm = atoi(self->buffer); // Convert string to int
    if (SYNC(&music_player, change_tempo, bpm))
      print_fm("Changed Tempo: %d\n", bpm);
    else
      print_str("Tempo out of range\n");

    self->index = 0;
    break;

  case 'k':
    self->buffer[self->index] = '\0';

    int new_key = atoi(self->buffer);

    if (SYNC(&music_player, change_key, new_key))
    {
      print_fm("Key: %d\n", new_key);
    }
    else
    {
      print_str("Key out of range\n");
    }

    self->index = 0;

    break;

  case 'w':
    if (SYNC(&tone_generator, change_volume, 1))
    {
      print_fm("Volume: %d\n", tone_generator.volume);
    }
    else
    {
      print_str("Volume is at max.\n");
    }
    break;

  case 's':
    if (SYNC(&tone_generator, change_volume, -1))
    {
      print_fm("Volume: %d\n", tone_generator.volume);
    }
    else
    {
      print_str("Volume is at min.\n");
    }
    break;

  case 'm':
    if (SYNC(&tone_generator, toggle_mute, 0))
    {
      print_str("Volume is muted.\n");
    }
    else
    {
      print_fm("Unmuted at volume: %d\n", tone_generator.volume);
    }
    break;

  default:
    // Only allow new characters if the buffer doesn't risk getting a buffer overflow.
    if (self->index < sizeof(self->buffer) - 1)
    {
      self->buffer[self->index++] = c;
    }
    else
    {
      print_str("Buffer overflow\n");
    }
    break;
  }
}

void startApp(App *self, int arg)
{
  CANMsg msg;

  CAN_INIT(&can0);
  SCI_INIT(&sci0);
  SCI_WRITE(&sci0, "Hello, hello...\n");
  // No DAC initialization needed for 0x4000741C

  ASYNC(&music_player, start_tone, 0);

  msg.msgId = 1;
  msg.nodeId = 1;
  msg.length = 6;
  msg.buff[0] = 'H';
  msg.buff[1] = 'e';
  msg.buff[2] = 'l';
  msg.buff[3] = 'l';
  msg.buff[4] = 'o';
  msg.buff[5] = 0;
  CAN_SEND(&can0, &msg);

  // Display initial settings/guide

  print_str("\nVIKTOR'S USER GUIDE\n");
  print_str("----------------------\n");
  print_str("Press: 'k' to enter key\n");
  print_str("Press: 't' to enter tempo\n");
  print_str("Controls: 'w' increase volume, 's' decrease volume, 'm' toggle mute\n");
}

int main()
{
  INSTALL(&sci0, sci_interrupt, SCI_IRQ0);
  INSTALL(&can0, can_interrupt, CAN_IRQ0);
  TINYTIMBER(&app, startApp, 0);
  return 0;
}
