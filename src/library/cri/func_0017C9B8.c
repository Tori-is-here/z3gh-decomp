#include "common.h"

void func_0017C9B8(s8 *target, s8 *source, u32 size)
{
    u32 rest = size & 31;
    s32 first;
    s32 second, third, fourth;

    for (; rest != 0; rest--) {
        *target = *source;
        source++;
        target++;
    }
    size >>= 5;
    for (; size != 0; size--) {
        first = *source++;
        second = *source++;
        third = *source++;
        fourth = *source++;
        target[0] = first;
        target[1] = second;
        target[2] = third;
        target[3] = fourth;
        first = *source++;
        second = *source++;
        third = *source++;
        fourth = *source++;
        target[4] = first;
        target[5] = second;
        target[6] = third;
        target[7] = fourth;
        first = *source++;
        second = *source++;
        third = *source++;
        fourth = *source++;
        target[8] = first;
        target[9] = second;
        target[10] = third;
        target[11] = fourth;
        first = *source++;
        second = *source++;
        third = *source++;
        fourth = *source++;
        target[12] = first;
        target[13] = second;
        target[14] = third;
        target[15] = fourth;
        target += 16;
        first = *source++;
        second = *source++;
        third = *source++;
        fourth = *source++;
        target[0] = first;
        target[1] = second;
        target[2] = third;
        target[3] = fourth;
        first = *source++;
        second = *source++;
        third = *source++;
        fourth = *source++;
        target[4] = first;
        target[5] = second;
        target[6] = third;
        target[7] = fourth;
        first = *source++;
        second = *source++;
        third = *source++;
        fourth = *source++;
        target[8] = first;
        target[9] = second;
        target[10] = third;
        target[11] = fourth;
        first = *source++;
        second = *source++;
        third = *source++;
        fourth = *source++;
        target[12] = first;
        target[13] = second;
        target[14] = third;
        target[15] = fourth;
        target += 16;
    }
}
