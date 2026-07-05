#include "WAVSoundSamples.h"

#include <math.h>
#include <stdbool.h>
#include <stdint.h>

#include "WAVFile.h"

#define M_PI 3.14159265358979323846

void setSample(CHANNELS channels, char amplitude, char* emptySample) {
    switch (channels) {
        case MONO:
            emptySample[0] = amplitude;
            emptySample[1] = amplitude;
            break;
        case LEFT_CHANNEL:
            emptySample[0] = amplitude;
            emptySample[1] = amplitude;
            emptySample[2] = 0x00;
            emptySample[3] = 0x00;
            break;
        case RIGHT_CHANNEL:
            emptySample[0] = 0x00;
            emptySample[1] = 0x00;
            emptySample[2] = amplitude;
            emptySample[3] = amplitude;
            break;
        case STEREO:
            emptySample[0] = amplitude;
            emptySample[1] = amplitude;
            emptySample[2] = amplitude;
            emptySample[3] = amplitude;
            break;
    }
}

// TODO: Mono sounds off???
// TODO: Make silence 0x01 instead of 0x00 to prevent clicks in the sound
void WAVSquareWave(char* data, uint32_t dataSize, uint16_t blockAlign,
                   uint32_t period, char amplitude, CHANNELS channels) {
    int counter = 0;
    int waveDist = period / 2;
    bool toggle = true;
    char silence[blockAlign], sample[blockAlign];

    setSample(channels, 0x01, silence);
    setSample(channels, amplitude, sample);

    for (int i = 0; i < dataSize; i += blockAlign) {
        if (toggle) {
            insertSample(data + i, sample, blockAlign);
        } else {
            insertSample(data + i, silence, blockAlign);
        }
        counter++;
        if (counter >= waveDist) {
            toggle = !toggle;
            counter = 0;
        }
    }
}

void WAVSinWave(char* data, uint32_t dataSize, uint16_t blockAlign,
                uint32_t period, char amplitude, CHANNELS channels) {
    char sample[blockAlign];
    setSample(channels, amplitude, sample);

    for (int i = 0, counter = 0; i < dataSize; i += blockAlign, counter++) {
        double sinValue = (sin((double)counter / period * 2 * M_PI) + 1) / 2; //Value normalized to [0, 1]
        char currentSample[blockAlign];
        for (int j = 0; j < blockAlign; j++) {
            if((char)(sample[j] * sinValue) == 0){
                currentSample[j] = 0x01; //0 value causes clicks in the sound so set to 1
            } else {
                currentSample[j] = (char)(sample[j] * sinValue);
            }
        }
        insertSample(data + i, currentSample, blockAlign);
    }
}

void WAVChangingSinWave(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t period, char amplitude, CHANNELS channels){
    char sample[blockAlign];
    setSample(channels, amplitude, sample);

    for (int i = 0, counter = 0; i < dataSize; i += blockAlign, counter++) {
        double currentPeriod = period + (period / 2) * sin((double)counter / (dataSize / blockAlign) * 2 * M_PI);
        double sinValue = (sin((double)counter / currentPeriod * 2 * M_PI) + 1) / 2; //Value normalized to [0, 1]
        char currentSample[blockAlign];
        for (int j = 0; j < blockAlign; j++) {
            if((char)(sample[j] * sinValue) == 0){
                currentSample[j] = 0x01; //0 value causes clicks in the sound so set to 1
            } else {
                currentSample[j] = (char)(sample[j] * sinValue);
            }
        }
        insertSample(data + i, currentSample, blockAlign);
    }
}

void WAVSpeedingUpSinWave(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t period, char amplitude, CHANNELS channels){
    char sample[blockAlign];
    setSample(channels, amplitude, sample);
    double currentPeriod = (double)period;

    for (int i = 0, counter = 0; i < dataSize; i += blockAlign, counter++) {
        double sinValue = (sin((double)counter / currentPeriod * 2 * M_PI) + 1) / 2; //Value normalized to [0, 1]
        char currentSample[blockAlign];
        for (int j = 0; j < blockAlign; j++) {
            if((char)(sample[j] * sinValue) == 0){
                currentSample[j] = 0x01; //0 value causes clicks in the sound so set to 1
            } else {
                currentSample[j] = (char)(sample[j] * sinValue);
            }
        }
        insertSample(data + i, currentSample, blockAlign);
        currentPeriod *= 0.999999;
    }
}

void WAVSlowingDownSinWave(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t period, char amplitude, CHANNELS channels){
    char sample[blockAlign];
    setSample(channels, amplitude, sample);
    double currentPeriod = (double)period;

    for (int i = 0, counter = 0; i < dataSize; i += blockAlign, counter++) {
        double sinValue = (sin((double)counter / currentPeriod * 2 * M_PI) + 1) / 2; //Value normalized to [0, 1]
        char currentSample[blockAlign];
        for (int j = 0; j < blockAlign; j++) {
            if((char)(sample[j] * sinValue) == 0){
                currentSample[j] = 0x01; //0 value causes clicks in the sound so set to 1
            } else {
                currentSample[j] = (char)(sample[j] * sinValue);
            }
        }
        insertSample(data + i, currentSample, blockAlign);
        currentPeriod *= 1.000001;
    }
}

void WAVPattern1(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t sampleRate, CHANNELS channels){
    char sample[blockAlign], silence[blockAlign];
    char amplitude = 0x11;
    setSample(channels, amplitude, sample);
    setSample(channels, 0x01, silence);
    int change = 0x11;
    int counter = 0;
    int segmentLength = sampleRate * blockAlign; //1 second segments

    for (int i = 0; i < dataSize; i += blockAlign) {
        insertSample(data + i, sample, blockAlign);
        counter++;
        if(counter >= segmentLength){
            counter = 0;
            if (amplitude + change >= 0xFF || amplitude + change <= 0x00){
                change = -change;
            }
            amplitude += change;
            setSample(channels, amplitude, sample);
        }
    }
}

void WAVPattern2(char* data, uint32_t dataSize, uint16_t blockAlign, uint32_t sampleRate, CHANNELS channels){
    //TODO: Make sinusoidal pattern instead of linear
}