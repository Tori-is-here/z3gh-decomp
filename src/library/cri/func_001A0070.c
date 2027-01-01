/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    long long current;
    long long max;
    long long min;
    int count;
} SftmrTsum;
void func_001A0070(SftmrTsum *tsum, long long delta)
{
    tsum->current += delta;
    tsum->max = (delta < tsum->max) ? delta : tsum->max;
    tsum->min = (delta > tsum->min) ? delta : tsum->min;
    tsum->count++;
}
