#ifndef EQ_H
#define EQ_H
#define PI 3.14159265358979323846

void filter(float target[NUM_BANDS][2], float* samples, uint32_t sampleRate,uint64_t framesRead);

#endif