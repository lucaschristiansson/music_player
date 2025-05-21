#include "MusicPlayer.h"
#include "ToneGenerator.h"
#include "App.h"

#include <stdlib.h>

void canReceiver(CANMsg *msg, PLAYER_MODE mode)
{

    if (musicPlayer.mode == CONDUCTOR)
        return;

    const int actionId = msg->msgId;

    const int data = atoi((char *)msg->buff);
    const int dataLen = msg->length;

    switch (actionId)
    {
    case PLAY_MUSIC:
        if (SYNC(&musicPlayer, startMusic, 0))
        {
            SCI_WRITE(&sci0, "Started music.\n");
        }
        else
        {
            SCI_WRITE(&sci0, "Music already playing.\n");
        }
        break;
    case STOP_MUSIC:
        if (SYNC(&musicPlayer, stopMusic, 0))
        {
            SCI_WRITE(&sci0, "Stopped music.\n");
        }
        else
        {
            SCI_WRITE(&sci0, "Music already stopped.\n");
        }
        break;
    case CHANGE_VOLUME:
        if (dataLen == 0)
            return;

        if (SYNC(&toneGenerator, changeVolume, data))
        {
            printFm("Volume: %d\n", SYNC(&toneGenerator, getVolume, 0));
            if (data > 0)
            {
                SCI_WRITE(&sci0, "Volume is already maximum.\n");
            }
            else
            {
                SCI_WRITE(&sci0, "Volume is already minimum.\n");
            }
        }
        break;
    case CHANGE_TEMPO:
        if (dataLen == 0)
            return;
        if (SYNC(&musicPlayer, changeTempo, data))
        {
            printFm("Changed Tempo: %d\n", data);
        }
        else
        {
            SCI_WRITE(&sci0, "Tempo out of range\n");
        }
        break;
    case CHANGE_KEY:
        if (dataLen == 0)
            return;
        if (SYNC(&musicPlayer, changeKey, data))
        {
            printFm("Changed Key: %d\n", data);
        }
        else
        {
            SCI_WRITE(&sci0, "Key out of range\n");
        }
        break;
    case TOGGLE_MUTE:
        if (SYNC(&toneGenerator, toggleMute, 0))
        {
            SCI_WRITE(&sci0, "Music is muted.\n");
        }
        else
        {
            SCI_WRITE(&sci0, "Music is not muted.\n");
        }
        break;

    default:
        break;
    }
}

void canSender(Can *self, ACTION action, char *data, int dataLen)
{
    if (dataLen > 8) 
        return;
    CANMsg msg;
    msg.msgId = action;
    msg.nodeId = NOTE_ID;

    for (int i = 0; i < dataLen; i++)
        msg.buff[i] = data[i];

    msg.length = dataLen;

    CAN_SEND(self, &msg);
}