#include "ToneGenerator.h"
#include "Values.h"

void set_indice(ToneGenerator *self, int indice)
{
    if (indice < MIN_INDICE || indice > MAX_INDICE)
        return;

    self->indice = indice;
    self->period = get_period_from_indice(indice);
}

void set_in_gap(ToneGenerator *self, bool gap_state) {
    self->in_gap = gap_state;
}

bool toggle_mute(ToneGenerator *self)
{
    self->is_muted = !self->is_muted;

    if (self->is_muted)
        *DAC_PT = 0;

    return self->is_muted;
}

bool change_volume(ToneGenerator *self, int change)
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

void tone_gen(ToneGenerator *self)
{

    if (!self->is_muted)
    {
        self->tone_state ^= 1;

        *DAC_PT = self->tone_state ? self->volume : 0;
    }
    else
        *DAC_PT = 0;

    if (!self->in_gap)
        SEND(USEC(self->period), USEC(100), self, tone_gen, 0);
}