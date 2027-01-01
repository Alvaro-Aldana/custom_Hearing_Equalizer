/*
file: eq.c
author: Alvaro Aldana
goal: Filter the music using a biquad filter, matrix correction so combined 
filtering adds up correctly
Input: Target gain, samples, sample rate
Output: Filtered samples
*/
#include <stdio.h>
#include <math.h>
#include "audiogram.h"
#include <stdint.h>
#include "eq.h"

void filter(float target[NUM_BANDS][2], float* samples, uint32_t sampleRate,uint64_t framesRead) {
    /* biquad filter https://www.w3.org/TR/audio-eq-cookbook/ "direct formula 1"
    y[n] = (b0/a0)x[n] + (b1/a0)x[n-1] + (b2/a0)x[n-2] - (a1/a0)y[n-1] - (a2/a0)y[n-2]
    f0 = targeted freqeuncy = freq[i]
    Fs = sampleRate
    𝜔0=2𝜋f0/Fs 
    dB gain = target change in dB
    A = 10^(dB gain/40)
    Q = √freq[i] / (√(freq[i+1]) − √(freq[i-1]))
    𝛼 = sin𝜔0/(2Q)

    peakingEQ
    b0 =1+𝛼𝐴
    b1 =−2cos𝜔0
    b2 =1−𝛼𝐴
    a0 =1+𝛼/𝐴
    a1 =−2cos𝜔0
    a2 =1−𝛼/𝐴
    
    */
    // when looping through freq go form 1-11, 0 and 12 are placeholders
    const double freq[] = {62.5,125,250,500,750,1000,1500,2000,3000,4000,6000,8000,10667};
    // 11 filters at each specefic frequency, on both ears
    for (int ear = 0; ear < 2; ear++) { // 0 = left, 1 = right
        for (int i = 1; i <= 11; i++) {
            double mem[3][2] = {{0,0},{0,0},{0,0}}; // (raw[-2], filtered[-2]),(),()
            double omega0 = 2*PI*freq[i]/sampleRate;
            double _A = pow(10,target[i-1][ear]/40);
            double Q = sqrt(freq[i])/(sqrt(freq[i+1])-sqrt(freq[i-1]));
            double alpha = sin(omega0)/(2*Q);
            double b0 = 1+alpha*_A;
            double b1 = -2*cos(omega0);
            double b2 = 1-alpha*_A;
            double a0 = 1+alpha/_A;
            double a1 = -2*cos(omega0);
            double a2 = 1-alpha/_A;
            for (uint64_t n = 0; n< framesRead; n++) {
                mem[2][0] = samples[n * 2 + ear]; // storing current raw
                samples[n * 2 + ear] = (b0/a0)*mem[2][0] + (b1/a0)*mem[1][0] + (b2/a0)*mem[0][0] - (a1/a0)*mem[1][1] - (a2/a0)*mem[0][1];
                mem[2][1] = samples[n * 2 + ear]; // storing current filtered
                mem[0][0] = mem[1][0];
                mem[0][1] = mem[1][1];
                mem[1][0] = mem[2][0];
                mem[1][1] = mem[2][1];
            }
            
        }
    }
    // matrix correction

}