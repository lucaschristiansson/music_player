#include "ToneGenerator.h"
#include "Values.h"


// Changr this to setPeriod instead, I don't think the self->imdice is used anywhere
void setIndice(ToneGenerator *self, int indice)
{
    if (indice < MIN_INDICE || indice > MAX_INDICE)
        return;

    self->indice = indice;
    self->period = PERIODS[indice - MIN_INDICE];
}

void setInGap(ToneGenerator *self, bool gapState) {
    self->inGap = gapState;
}

bool toggleMute(ToneGenerator *self)
{
    self->isMuted = !self->isMuted;

    if (self->isMuted)
        *DAC_PT = 0;

    return self->isMuted;
}

bool changeVolume(ToneGenerator *self, int change)
{
    self->volume += change;
    if (self->volume > MAX_VOL)
    {
        self->volume = MAX_VOL;
        return false;
    }
    else if (self->volume < MIN_VOL)
    {
        self->volume = MIN_VOL;
        return false;
    }
    return true;
}

int getVolume(ToneGenerator *self, int unused)
{
    return self->volume;
}

void toneGen(ToneGenerator *self)
{

    if (!self->isMuted)
    {
        self->toneState ^= 1;

        *DAC_PT = self->toneState ? self->volume : 0;
    }
    else
        *DAC_PT = 0;

    if (!self->inGap)
        SEND(USEC(self->period), USEC(100), self, toneGen, 0);
}