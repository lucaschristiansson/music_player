#ifndef MUSIC_PLAYER_H
#define MUSIC_PLAYER_H

#include "TinyTimber.h"
#include "Values.h"
#include "canTinyTimber.h"

#include <stdbool.h>

#define initMusicPlayer() { initObject(), 0, false, DEFAULT_KEY, DEFAULT_BPM, CONDUCTOR }

#define NOTE_ID 0

typedef enum{
  CONDUCTOR,
  MUSICIAN,
} PLAYER_MODE;
typedef enum {
  PLAY_MUSIC,
  STOP_MUSIC,
  CHANGE_VOLUME,
  CHANGE_TEMPO,
  CHANGE_KEY,
  TOGGLE_MUTE,
} ACTION;

typedef struct {
    Object super;
  
    int tone_index;

    bool is_active;
  
    int key;
    int tempo;

    PLAYER_MODE mode;
} MusicPlayer;


void can_handler(MusicPlayer *self, CANMsg *msg);
void can_sender(Can *self, ACTION action, char *data, int data_len);

void start_tone(MusicPlayer *self, int);
void stop_tone(MusicPlayer *self, int);

bool start_music(MusicPlayer *self, int unused);
bool stop_music(MusicPlayer *self, int unused);

bool change_tempo(MusicPlayer *self, int bpm);
bool change_key(MusicPlayer *self, int key);

extern MusicPlayer music_player;

#endif