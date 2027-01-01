/*
file: audio_io.c
author: Alvaro Aldana
goal: Decode mp3 and wav files and save new filtered songs
Input: File name
Output: Samples, sample rate, channels, length
*/

#include <stdlib.h>
#include <stdio.h>
#include "audio_io.h"



#define DR_MP3_IMPLEMENTATION
    #include "dr_mp3.h"
#define DR_MP3_NO_STDIO
#define DR_MP3_NO_SIMD
#define DR_WAV_IMPLEMENTATION
    #include "dr_wav.h"
    

drmp3 mp3;
drwav wav;


int open_mp3(struct audio_io* a) {
    if (!drmp3_init_file(&mp3, a->file_name, NULL)) {
        // Failed to open file
        return -1;
    } 
    a->mp3_channels = mp3.channels;
    a->mp3_sampleRate = mp3.sampleRate;
    drmp3_uint64 frameCount = drmp3_get_pcm_frame_count(&mp3);
    if (frameCount==0) {
        drmp3_uninit(&mp3);
        return -1;
    }
    a->samples = malloc(frameCount*a->mp3_channels*sizeof(float));
    if (a->samples == NULL) {
        drmp3_uninit(&mp3);
        return -1;
    }
    a->framesRead = drmp3_read_pcm_frames_f32(&mp3, frameCount, a->samples);
    snprintf(a->base_name, sizeof(a->base_name), "%s",a->file_name);
    char *dot = strrchr(a->base_name, '.');
if (dot != NULL) *dot = '\0';
    drmp3_uninit(&mp3); // closes
    return 0;
}

int save_wav(struct audio_io* a) {
    drwav_data_format format;
    format.container = drwav_container_riff;     // <-- drwav_container_riff = normal WAV files, drwav_container_w64 = Sony Wave64.
    format.format = DR_WAVE_FORMAT_IEEE_FLOAT;          // <-- Any of the DR_WAVE_FORMAT_* codes.
    format.channels = a->mp3_channels;
    format.sampleRate = a->mp3_sampleRate;
    format.bitsPerSample = 32;
    char out_name[1100];
    snprintf(out_name, sizeof(out_name), "%s_eq.wav", a->base_name);
    drwav_init_file_write(&wav, out_name, &format, NULL);


    drwav_uint64 framesWritten = drwav_write_pcm_frames(&wav, a->framesRead, a->samples);
    drwav_uninit(&wav);
    return 0;
}
// save mp3
//brew install lame
int save_mp3(struct audio_io* a) {
    return 0;
}
void freeSong(struct audio_io* a) {
    free(a->samples);
}






