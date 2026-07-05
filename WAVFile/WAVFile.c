#include "WAVFile.h"
#include <string.h>
#include <byteswap.h>
#include <stdio.h>

int writeWAVFile(WAVFile *file,uint16_t numChannels, uint32_t sampleRate, uint16_t bitsPerSample, char* data, uint32_t seconds){
    uint32_t subchunk2Size = sampleRate * numChannels * (bitsPerSample / 8) * seconds;
    
    memcpy(file->chunkID, "RIFF", 4);
    file->chunkSize =  36 + subchunk2Size;
    memcpy(file->format, "WAVE", 4);
    memcpy(file->subchunk1ID, "fmt ", 4);
    file->subchunk1Size = 16;//PCM only
    file->audioFormat =  1;//PCM only
    file->numChannels =  numChannels;
    file->sampleRate = sampleRate;
    file->byteRate = sampleRate * numChannels * (bitsPerSample / 8);
    file->blockAlign = numChannels * (bitsPerSample / 8);
    file->bitsPerSample = bitsPerSample;
    memcpy(file->subchunk2ID, "data", 4);
    file->subchunk2Size =  subchunk2Size;
    file->data = data;
    return 0;
}

void printWAVFileInfo(WAVFile *file){
    printf("Chunk ID: %.4s\n", file->chunkID);
    printf("Chunk Size: %u\n", file->chunkSize);
    printf("Format: %.4s\n", file->format);
    printf("Subchunk1 ID: %.4s\n", file->subchunk1ID);
    printf("Subchunk1 Size: %u\n", file->subchunk1Size);
    printf("Audio Format: %u\n", file->audioFormat);
    printf("Number of Channels: %u\n", file->numChannels);
    printf("Sample Rate: %u\n", file->sampleRate);
    printf("Byte Rate: %u\n", file->byteRate);
    printf("Block Align: %u\n", file->blockAlign);
    printf("Bits Per Sample: %u\n", file->bitsPerSample);
    printf("Subchunk2 ID: %.4s\n", file->subchunk2ID);
    printf("Subchunk2 Size: %u\n", file->subchunk2Size);
}

int saveWAVFile(WAVFile *file, const char* filename){
    FILE *f = fopen(filename, "wb");
    if (f == NULL){
        printf("Error opening file for writing\n");
        return -1;
    }
    fwrite(file->chunkID, sizeof(char), 4, f);
    fwrite(&file->chunkSize, sizeof(uint32_t), 1, f);
    fwrite(file->format, sizeof(char), 4, f);
    fwrite(file->subchunk1ID, sizeof(char), 4, f);
    fwrite(&file->subchunk1Size, sizeof(uint32_t), 1, f);
    fwrite(&file->audioFormat, sizeof(uint16_t), 1, f);
    fwrite(&file->numChannels, sizeof(uint16_t), 1, f);
    fwrite(&file->sampleRate, sizeof(uint32_t), 1, f);
    fwrite(&file->byteRate, sizeof(uint32_t), 1, f);
    fwrite(&file->blockAlign, sizeof(uint16_t), 1, f);
    fwrite(&file->bitsPerSample, sizeof(uint16_t), 1, f);
    fwrite(file->subchunk2ID, sizeof(char), 4, f);
    fwrite(&file->subchunk2Size, sizeof(uint32_t), 1, f);
    fwrite(file->data, sizeof(char), file->subchunk2Size, f);
    fclose(f);
    return 0;
}

int insertSample(char* data, char* sample, uint32_t sampleSize){
    for(uint32_t i=0; i<sampleSize; i++){
        data[i] = sample[i];
    }
    return 0;
}

