#ifndef VALUES_H
#define VALUES_H

#define MIN_VOL 1
#define MAX_VOL 20

#define MIN_INDICE -10
#define MAX_INDICE 14

#define MIN_TEMPO 60
#define MAX_TEMPO 240

#define MIN_KEY -5
#define MAX_KEY 5
#define DEFAULT_KEY 0


#define GAP 50

extern const int INDICES[32];
extern const int PERIODS[MAX_INDICE - MIN_INDICE + 1];
extern const float BEATS[32];

#define DEFAULT_BPM (120)

#define BEAT_A (1.)
#define BEAT_B (BEAT_A / 2.)
#define BEAT_C (BEAT_A * 2.)

#define DAC_PT (((volatile unsigned char *)0x4000741C))

int get_period_from_indice(int indice);

#endif