#ifndef MUSIC_PLAYER_H
#define MUSIC_PLAYER_H

#include "TinyTimber.h"
#include "Values.h"
#include "canTinyTimber.h"

#include <stdbool.h>

#define initMusicPlayer() {initObject(), 0, false, DEFAULT_KEY, DEFAULT_BPM, CONDUCTOR}

typedef enum
{
  CONDUCTOR,
  MUSICIAN,
} PLAYER_MODE;

typedef struct
{
  Object super;

  int toneIndex;

  bool isActive;

  int key;
  int tempo;

  PLAYER_MODE mode;

} MusicPlayer;

void startTone(MusicPlayer *self, int);
void stopTone(MusicPlayer *self, int);

bool startMusic(MusicPlayer *self, int unused);
bool stopMusic(MusicPlayer *self, int unused);

bool changeTempo(MusicPlayer *self, int bpm);
bool changeTempoUncensored(MusicPlayer *self, int bpm);
bool changeKey(MusicPlayer *self, int key);

#endif