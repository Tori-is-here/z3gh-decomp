/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int pos;
    unsigned int addr;
    unsigned int size;
} SfdItem_15B0;
typedef struct {
    int tmpref;
    int ofst;
    int max;
    SfdItem_15B0 ptsent;
} SfdPtsComp_15B0;
typedef struct {
    unsigned char pad[0x14C];
    int baseTime;
} SfdTim_15B0;
typedef struct {
    int horizontal_size, vertical_size, mb_width, mb_height;
    int frame_rate_code;
    int temporal_reference;
    int picture_coding_type;
} M2vPicAtr_15B0;
extern int D_0041EE10[];
int func_00195E30(int count, int rate);
int memcmp(const void *a, const void *b, unsigned int n);
int func_00195CB8(SfdTim_15B0 *timer, SfdPtsComp_15B0 *comp, M2vPicAtr_15B0 *pic, SfdItem_15B0 *entry,
                  int newGop)
{
    int rate = D_0041EE10[pic->frame_rate_code];
    int number = pic->temporal_reference;
    int origin;
    int time;
    int distance;

    if (timer->baseTime < 0) {
        origin = entry->pos - func_00195E30(number, rate);
        if (origin < 0) {
            origin = 0;
        }
        timer->baseTime = origin;
    }
    time = entry->pos - timer->baseTime;
    if (time < 0) {
        time = 0;
    }
    if (memcmp(&comp->ptsent, entry, 4) != 0) {
        int type = pic->picture_coding_type;

        comp->ptsent = *entry;
        comp->tmpref = number;
        comp->ofst = 0;
        if (type == 3) {
            comp->max = 1;
        } else {
            comp->max = 0;
        }
    } else {
        if (newGop) {
            comp->ofst += comp->max + 1;
            comp->max = 0;
            comp->tmpref = 0;
        }
        distance = number - comp->tmpref;
        comp->max = (comp->max > distance) ? comp->max : distance;
        time += func_00195E30(comp->ofst + distance, rate);
        if (time < 0) {
            time = 0;
        }
    }
    return time;
}
