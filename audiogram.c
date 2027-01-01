/*
file: audiogram.c
author: Alvaro Aldana
goal: compares individual audiogram to optimal JIAS curve and derives the 
target dB for each frequency range
Input: Individualized audiogram
Output: Target gains in dB
*/
/* https://www.sciencepublishinggroup.com/article/10.11648/j.pbs.20211002.12
Section 3.5
Optimal hearing curve:
125 Hz: 20dB, 
250 Hz: 15 dB,
500 Hz: 12 dB, 
750 Hz: 10 dB, 
1000 Hz: 5 dB, 
1500 Hz: 0dB, 
2000 Hz: -5 dB, 
3000 Hz: -10 dB, 
4000 Hz: -10 dB,
6000 Hz: 5 dB, 
8000 Hz: 0 dB 
*/


#include "audiogram.h"
#define NUM_BANDS 11

void calc_target(struct audiogram* a) {
    const int optimal_arr[] = {20,15,12,10,5,0,-5,-10,-10,5,0};
    int temp=0;
    // computing target gap
    for (int i = 0; i < NUM_BANDS; i++) {
        temp = a->ind_L_arr[i]-optimal_arr[i];
        a->target_arr[i][LEFT] = 0;
        if (temp>0) a->target_arr[i][LEFT] = 0.4*(float)(temp);
        if (temp<0) a->target_arr[i][LEFT] = 0.6*(float)(temp);
        temp = a->ind_R_arr[i]-optimal_arr[i];
        a->target_arr[i][RIGHT] = 0;
        if (temp>0) a->target_arr[i][RIGHT] = 0.4*(float)(temp);
        if (temp<0) a->target_arr[i][RIGHT] = 0.6*(float)(temp);
    }
}
