#include "Values.h"

const int INDICES[32] = {
    0, 2, 4, 0, 0, 2, 4, 0, 4, 5, 7,
    4, 5, 7, 7, 9, 7, 5, 4, 0, 7, 9,
    7, 5, 4, 0, 0, -5, 0, 0, -5, 0};

const int PERIODS[MAX_INDICE - MIN_INDICE + 1] = {
    2024, 1911, 1803, 1702,
    1607, 1516, 1431, 1351,
    1275, 1203, 1136, 1072,
    1012, 955,  901,  851,
    803,  758,  715,  675,
    637,  601,  568,  536,
    506
};


// The beat array should be: a a a a a a a a a a b a a b c c c c a a c c c c a a a a b a a b
const float BEATS[32] = {
    BEAT_A, BEAT_A, BEAT_A, BEAT_A, 
    BEAT_A, BEAT_A, BEAT_A, BEAT_A,
    BEAT_A, BEAT_A, BEAT_B, BEAT_A, 
    BEAT_A, BEAT_B, BEAT_C, BEAT_C,
    BEAT_C, BEAT_C, BEAT_A, BEAT_A, 
    BEAT_C, BEAT_C, BEAT_C, BEAT_C,
    BEAT_A, BEAT_A, BEAT_A, BEAT_A, 
    BEAT_B, BEAT_A, BEAT_A, BEAT_B
};



int get_period_from_indice(int indice) {
    // Check if the indice is within the valid range
    if (indice < MIN_INDICE || indice > MAX_INDICE) {
        return -1;
    }
    return PERIODS[indice - MIN_INDICE];
}