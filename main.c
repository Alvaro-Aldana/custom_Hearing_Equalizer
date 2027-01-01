/*
file: main.c
author: Alvaro Aldana
goal: 
Input: 
Output: 
*/
#include <stdio.h>
#include "audio_io.h"
#include "audiogram.h"
#include "eq.h"


int main(void) {
    struct audio_io s1 = { .file_name = "demo.mp3" };
    struct audiogram a1 = {
    // Example listener: Kocyla-Lukasiewicz (2020), Table 1, p. 13
    //            125  250  500  750   1k 1.5k   2k   3k   4k   6k   8k
    .ind_L_arr = { 15,   5,  -5,   0,   5,   5,   5,   5,   5,   5,  15 },
    .ind_R_arr = {  5, -10,  -5,  -5, -10,  15,  -5, -10,   5,  -5,  -5 }
};
    open_mp3(&s1);
    calc_target(&a1);
    filter(a1.target_arr, s1.samples, s1.mp3_sampleRate, s1.framesRead);
    save_wav(&s1);
    freeSong(&s1);
}
