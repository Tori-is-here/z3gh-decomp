/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdTimeCode {
    int rate;
    int drop;
    int hour;
    int minute;
    int second;
    int frame;
    int add;
    short repeat;
    short field;
} SfdTimeCode;
extern int D_0041EBB8[];
void func_00196650(SfdTimeCode *src, SfdTimeCode *dst)
{
    int rate;
    int round;
    int fields;
    int frame;
    int hour;
    int minute;
    int second;
    rate = src->rate;
    round = D_0041EBB8[rate];
    fields = src->repeat + src->field;
    frame = src->frame + src->add + 1;
    frame += fields / 2;
    fields %= 2;
    hour = src->hour;
    minute = src->minute;
    second = src->second;
    second += frame / round;
    frame %= round;
    minute += second / 60;
    second %= 60;
    hour += minute / 60;
    minute %= 60;
    if (src->drop != 0 && second == 0 && minute % 10 != 0 && (frame == 0 || frame == 1)) {
        frame = 2;
    }
    dst->rate = rate;
    dst->drop = src->drop;
    dst->hour = hour;
    dst->minute = minute;
    dst->second = second;
    dst->frame = frame;
    dst->field = fields;
}
