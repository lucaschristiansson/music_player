#include "MusicPlayer.h"
#include "Values.h"
#include "ToneGenerator.h"

bool change_tempo(MusicPlayer *self, int bpm)
{
    if (bpm < MIN_TEMPO || bpm > MAX_TEMPO)
        return false;

    self->tempo = bpm;

    return true;
}

bool change_key(MusicPlayer *self, int key)
{
    if (key > MAX_KEY || key < MIN_KEY)
        return false;

    self->key = key;

    return true;
}

void start_tone(MusicPlayer *self, int unused)
{
    SYNC(&tone_generator, set_in_gap, false);

    SYNC(&tone_generator, set_indice, INDICES[self->tone_index] + self->key);

    int curToneLength = (60000 / (self->tempo * BEATS[self->tone_index]));

    ASYNC(&tone_generator, tone_gen, 0);

    // Make the tone index loop back to 0 after 31.
    self->tone_index = (self->tone_index + 1) % 32;

    SEND(MSEC(curToneLength - GAP), MSEC(GAP), self, stop_tone, 0);
}

void stop_tone(MusicPlayer *self, int unused)
{
    SYNC(&tone_generator, set_in_gap, true);

    int nextToneLength = (60000 / (self->tempo * BEATS[self->tone_index]));

    SEND(MSEC(GAP), MSEC(nextToneLength), self, start_tone, 0);
}
