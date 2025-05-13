#ifndef TONE_GENERATOR_H
#define TONE_GENERATOR_H

#include "TinyTimber.h"
#include <stdbool.h>

#define initToneGenerator()                                                    \
  { initObject(), true, false, 0, 0, 0, 5}

typedef struct {
    Object super;
  
    bool in_gap;
    bool is_muted;
  
    int indice;
    int period;
  
    int tone_state;
  
    int volume;
} ToneGenerator;

extern ToneGenerator tone_generator;

void tone_gen(ToneGenerator *self);

bool toggle_mute(ToneGenerator *self);

void set_in_gap(ToneGenerator *self, bool gap_state);

bool change_volume(ToneGenerator *self, int change);

void set_indice(ToneGenerator *self, int indice);


#endif