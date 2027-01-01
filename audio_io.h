
#include <stdint.h>

#ifndef AUDIO_IO_H
#define AUDIO_IO_H
struct audio_io {
    float* samples;
    uint32_t mp3_channels;
    uint32_t mp3_sampleRate;
    uint64_t framesRead;
    const char* file_name;
    char base_name[1024];
};
int open_mp3(struct audio_io* a);
int save_wav(struct audio_io* a);
void freeSong(struct audio_io* a);

#endif