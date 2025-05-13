#ifndef MUSIC_PLAYER_H
#define MUSIC_PLAYER_H

#include "TinyTimber.h"
#include "Values.h"

#include <stdbool.h>

#define initMusicPlayer()                                                      \
  { initObject(), 0, DEFAULT_KEY, DEFAULT_BPM }

typedef struct {
    Object super;
  
    int tone_index;
  
    int key;
    int tempo;
} MusicPlayer;


void start_tone(MusicPlayer *self, int);
void stop_tone(MusicPlayer *self, int);

bool change_tempo(MusicPlayer *self, int bpm);
bool change_key(MusicPlayer *self, int key);

extern MusicPlayer music_player;

#endif