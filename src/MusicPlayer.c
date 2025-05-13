#include "MusicPlayer.h"
#include "Values.h"
#include "ToneGenerator.h"
#include "canTinyTimber.h"
#include "App.h"
#include <stdlib.h>

void can_handler(MusicPlayer *self, CANMsg *msg)
{
    if (self->mode == CONDUCTOR)
        return;
    const int action_id = msg->msgId;

    const int data = atoi((char *)msg->buff);
    const int data_len = msg->length;


    switch (action_id)
    {
    case PLAY_MUSIC:
        if (SYNC(self, start_music, 0))
        {
            print_str("Started music.\n");
        }
        else
        {
            print_str("Music already playing.\n");
        }
        break;
    case STOP_MUSIC:
        if (SYNC(self, stop_music, 0))
        {
            print_str("Stopped music.\n");
        }
        else
        {
            print_str("Music already stopped.\n");
        }
        break;
    case CHANGE_VOLUME:
        if (data_len == 0)
            return;

        if (SYNC(&tone_generator, change_volume, data))
        {
            print_fm("Volume: %d\n", tone_generator.volume);
            if (data > 0)
            {
                print_str("Volume is already maximum.\n");
            }
            else
            {
                print_str("Volume is already minimum.\n");
            }
        }
        break;
    case CHANGE_TEMPO:
        if (data_len == 0)
            return;
        if (SYNC(self, change_tempo, data))
        {
            print_fm("Changed Tempo: %d\n", data);
        }
        else
        {
            print_str("Tempo out of range\n");
        }
        break;
    case CHANGE_KEY:
        if (data_len == 0)
            return;
        if (SYNC(self, change_key, data))
        {
            print_fm("Changed Key: %d\n", data);
        }
        else
        {
            print_str("Key out of range\n");
        }
        break;
    case TOGGLE_MUTE:
        if (SYNC(&tone_generator, toggle_mute, 0))
        {
            print_str("Music is muted.\n");
        }
        else
        {
            print_str("Music is not muted.\n");
        }
        break;

    default:
        break;
    }
}

void can_sender(Can *self, ACTION action, char *data, int data_len)
{
    if (data_len > 8) 
        return;
    CANMsg msg;
    msg.msgId = action;
    msg.nodeId = NOTE_ID;

    for (int i = 0; i < data_len; i++)
        msg.buff[i] = data[i];

    msg.length = data_len;

    SYNC(self, can_send, &msg);
}

bool start_music(MusicPlayer *self, int unused)
{
    if (self->is_active)
        return false;

    self->is_active = true;
    self->tone_index = 0;

    ASYNC(self, start_tone, 0);

    return true;
}

bool stop_music(MusicPlayer *self, int unused)
{
    if (!self->is_active)
        return false;

    self->is_active = false;
    self->tone_index = 0;
    *DAC_PT = 0;

    SYNC(&tone_generator, set_in_gap, true);

    return true;
}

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
    if (!self->is_active)
        return;

    SYNC(&tone_generator, set_in_gap, false);

    SYNC(&tone_generator, set_indice, INDICES[self->tone_index] + self->key);

    int curToneLength = (60000 / (self->tempo * BEATS[self->tone_index]));

    SYNC(&tone_generator, tone_gen, 0);

    // Make the tone index loop back to 0 after 31.
    self->tone_index = (self->tone_index + 1) % 32;

    SEND(MSEC(curToneLength - GAP), MSEC(GAP), self, stop_tone, 0);
}

void stop_tone(MusicPlayer *self, int unused)
{
    if (!self->is_active)
        return;
    SYNC(&tone_generator, set_in_gap, true);

    int nextToneLength = (60000 / (self->tempo * BEATS[self->tone_index]));

    SEND(MSEC(GAP), MSEC(nextToneLength), self, start_tone, 0);
}
