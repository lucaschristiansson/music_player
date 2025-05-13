

#include "App.h"

#include "ToneGenerator.h"
#include "Values.h"
#include "MusicPlayer.h"
#include "canTinyTimber.h"
#include "sciTinyTimber.h"

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

App app = initApp();
MusicPlayer music_player = initMusicPlayer();
ToneGenerator tone_generator = initToneGenerator();

Can can0 = initCan(CAN_PORT0, &app, receiver);
Serial sci0 = initSerial(SCI_PORT0, &app, reader);

void receiver(App *self, int unused)
{
  CANMsg msg;

  CAN_RECEIVE(&can0, &msg);
  // SCI_WRITE(&sci0, msg.buff);

  can_handler(&music_player, &msg);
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
  switch (c)
  {
  case 't':
    self->buffer[self->index] = '\0'; // Terminate string

    can_sender(&can0, CHANGE_TEMPO, self->buffer, self->index);
    if (music_player.mode == CONDUCTOR)
    {
      int bpm = atoi(self->buffer); // Convert string to int

      if (SYNC(&music_player, change_tempo, bpm))
        print_fm("Changed Tempo: %d\n", bpm);
      else
        print_str("Tempo out of range\n");
    }
    self->index = 0;
    break;

  case 'k':
    self->buffer[self->index] = '\0';

    can_sender(&can0, CHANGE_KEY, self->buffer, self->index);
    if (music_player.mode == CONDUCTOR)
    {

      int new_key = atoi(self->buffer);

      if (SYNC(&music_player, change_key, new_key))
      {
        print_fm("Key: %d\n", new_key);
      }
      else
      {
        print_str("Key out of range\n");
      }
    }
    self->index = 0;

    break;

  case 'w':
    can_sender(&can0, CHANGE_VOLUME, "1", 1);
    if (music_player.mode == CONDUCTOR)
    {

      if (SYNC(&tone_generator, change_volume, 1))
      {
        print_fm("Volume: %d\n", tone_generator.volume);
      }
      else
      {
        print_str("Volume is at max.\n");
      }
    }
    break;

  case 's':

    can_sender(&can0, CHANGE_VOLUME, "-1", 2);
    if (music_player.mode == CONDUCTOR)
    {
      if (SYNC(&tone_generator, change_volume, -1))
      {
        print_fm("Volume: %d\n", tone_generator.volume);
      }
      else
      {
        print_str("Volume is at min.\n");
      }
    }
    break;

  case 'm':
    can_sender(&can0, TOGGLE_MUTE, "", 0);
    if (music_player.mode == CONDUCTOR)
    {
      if (SYNC(&tone_generator, toggle_mute, 0))
      {
        print_str("Volume is muted.\n");
      }
      else
      {
        print_fm("Unmuted at volume: %d\n", tone_generator.volume);
      }
    }
    break;

  case 'c':
    music_player.mode = CONDUCTOR;
    print_str("Connected as conductor\n");
    break;
  case 'v':
    music_player.mode = MUSICIAN;
    print_str("Connected as musician\n");
    break;

  case 'p':

    can_sender(&can0, PLAY_MUSIC, "", 0);
    if (music_player.mode == CONDUCTOR)
    {
      if (SYNC(&music_player, start_music, 0))
        print_str("Music is now playing.\n");
      else
        print_str("Music is already playing.\n");
    }

    break;
  case 'o':
    can_sender(&can0, STOP_MUSIC, "", 0);

    if (music_player.mode == CONDUCTOR)
    {

      if (SYNC(&music_player, stop_music, 0))
        print_str("Music is now stopped.\n");
      else
        print_str("Music is already stopped.\n");
    }

    break;
  default:
    if (!isdigit(c) && c != '-')
      return;
    print_fm("Rcv: '%c'\n", c);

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
  CAN_INIT(&can0);
  SCI_INIT(&sci0);

  ASYNC(&music_player, start_tone, 0);

  // Display initial settings/guide

  print_str("\nVIKTOR'S USER GUIDE\n");
  print_str("----------------------\n");
  print_str("Press: 'k' to enter key\n");
  print_str("Press: 't' to enter tempo\n");
  print_str("Press: 'p' to start music\n");
  print_str("Press: 'o' to stop music\n");
  print_str("Controls: 'w' increase volume, 's' decrease volume, 'm' toggle mute\n");
}

int main()
{
  INSTALL(&sci0, sci_interrupt, SCI_IRQ0);
  INSTALL(&can0, can_interrupt, CAN_IRQ0);
  TINYTIMBER(&app, startApp, 0);
  return 0;
}
