#include "MusicPlayer.h"
#include "Values.h"
#include "ToneGenerator.h"
#include "canTinyTimber.h"
#include "App.h"
#include <stdlib.h>


bool startMusic(MusicPlayer *self, int unused)
{
    if (self->isActive)
        return false;

    self->isActive = true;
    self->toneIndex = 0;
    ASYNC(&toneGenerator, setInGap, false);

    ASYNC(self, startTone, 0);

    ASYNC(&led, setLedPeriod, self->tempo);
    ASYNC(&led, ledLoop, 0);

    return true;
}

bool stopMusic(MusicPlayer *self, int unused)
{
    if (!self->isActive)
        return false;
    self->isActive = false;
    self->toneIndex = 0;

    *DAC_PT = 0;

    ASYNC(&toneGenerator, setInGap, true);
    ASYNC(&led, setLedState, DISABLED);

    return true;
}

bool changeTempo(MusicPlayer *self, int bpm)
{
    if (bpm < MIN_TEMPO || bpm > MAX_TEMPO)
        return false;

    self->tempo = bpm;

    if(self->isActive)
    {
        // Update LED blink period and restart blinking
        ASYNC(&led, setLedPeriod, bpm);
        ASYNC(&led, ledLoop, 0);
    }
    return true;
}

bool changeTempoUncensored(MusicPlayer *self, int bpm)
{
    if (bpm < MIN_TEMPO - 30 || bpm > MAX_TEMPO + 60)
        return false;

    self->tempo = bpm;

    if(self->isActive)
    {
        // Update LED blink period and restart blinking
        ASYNC(&led, setLedPeriod, bpm);
        ASYNC(&led, ledLoop, 0);
    }

    return true;
}

bool changeKey(MusicPlayer *self, int key)
{
    if (key > MAX_KEY || key < MIN_KEY)
        return false;

    self->key = key;

    return true;
}

void startTone(MusicPlayer *self, int unused)
{
    if (!self->isActive)
        return;

    ASYNC(&toneGenerator, setInGap, false);

    ASYNC(&toneGenerator, setIndice, INDICES[self->toneIndex] + self->key);

    int curToneLength = (60000 / (self->tempo * BEATS[self->toneIndex]));

    ASYNC(&toneGenerator, toneGen, 0);

    // Make the tone index loop back to 0 after 31.
    self->toneIndex = (self->toneIndex + 1) % 32;

    SEND(MSEC(curToneLength - GAP), MSEC(GAP), self, stopTone, 0);
}

void stopTone(MusicPlayer *self, int unused)
{
    if (!self->isActive)
        return;
    
    ASYNC(&toneGenerator, setInGap, true);

    int nextToneLength = (60000 / (self->tempo * BEATS[self->toneIndex]));

    SEND(MSEC(GAP), MSEC(nextToneLength), self, startTone, 0);
}
