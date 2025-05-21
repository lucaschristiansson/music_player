#ifndef TONE_GENERATOR_H
#define TONE_GENERATOR_H

#include "TinyTimber.h"
#include <stdbool.h>

#define initToneGenerator()                                                    \
  { initObject(), true, false, 0, 0, 0, 5}

typedef struct {
    Object super;
  
    bool inGap;
    bool isMuted;
  
    int indice;
    int period;
  
    int toneState;
  
    int volume;
} ToneGenerator;


void toneGen(ToneGenerator *self);

bool toggleMute(ToneGenerator *self);

void setInGap(ToneGenerator *self, bool gapState);

bool changeVolume(ToneGenerator *self, int change);
int getVolume(ToneGenerator *self, int unused);

void setIndice(ToneGenerator *self, int indice);

#endif
