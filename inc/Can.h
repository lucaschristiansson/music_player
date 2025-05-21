#include "canTinyTimber.h"
#include "MusicPlayer.h"

typedef enum {
  PLAY_MUSIC,
  STOP_MUSIC,
  CHANGE_VOLUME,
  CHANGE_TEMPO,
  CHANGE_KEY,
  TOGGLE_MUTE,
} ACTION;

typedef struct{
    Object super;
} CanHandler;

#define NOTE_ID 0

void canReceiver(CANMsg *msg, PLAYER_MODE mode);
void canSender(Can *self, ACTION action, char *data, int dataLen);