/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003A1100: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003a1100.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern int func_00104728(void *v, int n);
typedef struct {
    char _pad0[0x14C];
    int progressive_sequence;
    char _pad1[0x34];
    int picture_structure;
    int top_field_first;
    char _pad2[0x8];
    int repeat_first_field;
    char _pad3[0x4];
    int frame_centre_horizontal_offset[3];
    int frame_centre_vertical_offset[3];
} Mpeg;
void func_00106D80(Mpeg *v)
{
    int n;
    int i;

    if (v->progressive_sequence) {
        if (v->repeat_first_field)
            n = v->top_field_first ? 3 : 2;
        else
            n = 1;
    } else if (v->picture_structure != 3) {
        n = 1;
    } else {
        n = v->repeat_first_field ? 3 : 2;
    }
    for (i = 0; i < n; i++) {
        v->frame_centre_horizontal_offset[i] = func_00104728(v, 16);
        func_00104728(v, 1);
        v->frame_centre_vertical_offset[i] = func_00104728(v, 16);
        func_00104728(v, 1);
    }
}
