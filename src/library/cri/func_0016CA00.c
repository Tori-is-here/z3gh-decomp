#include "common.h"

typedef struct Filter {
    u8 pad_00[8];
    s32 *left;
    s32 *right;
    u8 pad_10[4];
    s32 position;
    s32 length;
    s32 left_in;
    s32 right_in;
    s32 dry;
    s32 wet;
} Filter;

extern const s32 D_0041B7C8[];

#define LIMIT(value)                                                                                         \
    if ((value) > 0x7FFF) {                                                                                  \
        value = 0x7FFF;                                                                                      \
    } else if ((value) < -0x8000) {                                                                          \
        value = -0x8000;                                                                                     \
    }

void func_0016CA00(Filter *arg0, s16 *arg1, s16 *arg2, s16 *arg3)
{
    s32 i;
    s32 *right_delay = arg0->right;
    s32 *left_delay = arg0->left;

    for (i = 0; i < 32; i++) {
        s32 left_in;
        s32 right_in;
        s32 left_wet;
        s32 right_wet;
        s32 left_next;
        s32 right_next;
        s32 left;
        s32 right;
        left_in = arg1[i] * D_0041B7C8[arg0->left_in] >> 12;
        right_in = arg1[i] * D_0041B7C8[arg0->right_in] >> 12;
        left = (left_in * D_0041B7C8[arg0->dry] >> 12) + *left_delay;
        right = (right_in * D_0041B7C8[arg0->dry] >> 12) + *right_delay;
        left_wet = left_in * D_0041B7C8[arg0->wet] >> 12;
        right_wet = right_in * D_0041B7C8[arg0->wet] >> 12;
        LIMIT(left) left_next = (left_wet * -3567 + right_wet * -2006) >> 12;
        LIMIT(right) right_next = (right_wet * 3567 + left_wet * 2006) >> 12;
        arg2[i] = left;
        *left_delay++ = left_next;
        arg3[i] = right;
        *right_delay++ = right_next;
    }
}
