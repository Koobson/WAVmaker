#ifndef WAVFILE_H
#define WAVFILE_H

#include <stdint.h>
// http://soundfile.sapp.org/doc/WaveFormat/
// https://learncplusplus.org/learn-how-to-read-the-wav-waveform-audio-file-format-in-c/
typedef struct WAVFile
{
    char chunkID[4];
    uint32_t chunkSize;
    char format[4];
    char subchunk1ID[4];
    uint32_t subchunk1Size;
    uint16_t audioFormat;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    char subchunk2ID[4];
    uint32_t subchunk2Size;
    char* data;
} WAVFile;

int insertSample(char* data, char* sample, uint32_t sampleSize);
int writeWAVFile(WAVFile *file,
                uint16_t numChannels,
                uint32_t sampleRate,
                uint16_t bitsPerSample,
                char* data,
                uint32_t seconds);
void printWAVFileInfo(WAVFile *file);
int saveWAVFile(WAVFile *file, const char* filename);

#endif 