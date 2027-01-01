#ifndef AUDIOGRAM_H
#define AUDIOGRAM_H
#define NUM_BANDS 11
#define LEFT 0
#define RIGHT 1
struct audiogram {
    int ind_R_arr[NUM_BANDS];
    int ind_L_arr[NUM_BANDS];
    float target_arr[NUM_BANDS][2];
};
void calc_target(struct audiogram* a);

#endif