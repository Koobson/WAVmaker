#ifndef WAVSOUND_SAMPLES_H
#define WAVSOUND_SAMPLES_H

#include <stdint.h>

typedef enum {
    MONO,
    LEFT_CHANNEL,
    RIGHT_CHANNEL,
    STEREO,
} CHANNELS;

void setSample(CHANNELS channels, char amplitude, char* emptySample);
void WAVSquareWave(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t period, char amplitude, CHANNELS channels);
void WAVSinWave(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t period, char amplitude, CHANNELS channels);
void WAVChangingSinWave(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t period, char amplitude, CHANNELS channels);
void WAVSpeedingUpSinWave(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t period, char amplitude, CHANNELS channels);
void WAVSlowingDownSinWave(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t period, char amplitude, CHANNELS channels);
void WAVPattern1(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t sampleRate, CHANNELS channels);
void WAVPattern2(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t sampleRate, CHANNELS channels);

#endif