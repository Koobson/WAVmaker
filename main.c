#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "WAVFile/WAVFile.h"
#include "WAVFile/WAVSoundSamples.h"

int main(int argc, char *argv[]) {
    WAVFile wavFile;
    uint32_t seconds = 16;
    uint16_t numChannels = 2;
    uint32_t sampleRate = 44100;
    uint16_t bitsPerSample = 16;
    
    uint16_t blockAlign = numChannels * (bitsPerSample / 8);
    size_t dataSize = sampleRate * numChannels * (bitsPerSample / 8) * seconds;
    char* data = malloc(dataSize);

    WAVSpeedingUpSinWave(data, dataSize, blockAlign, sampleRate, 0xCC, STEREO);

    writeWAVFile(&wavFile, numChannels, sampleRate, bitsPerSample, data, seconds);
    printWAVFileInfo(&wavFile);
    if(saveWAVFile(&wavFile, "output.wav") != 0){
        free(data);
        return 1;
    }
    free(data);
    return 0;
}