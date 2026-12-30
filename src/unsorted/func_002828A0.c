#include "m2c_prelude.h"

extern s32 D_0044AF0C[], D_0044AF08[], D_0044AF04[], D_0044AF00[];
extern s8 D_0046A5B0[], D_0046A5B1[], D_0046A5CC[];
extern s8 D_00543C20[];

void func_002828A0(s32 force_reset)
{
    s8 *state = D_00543C20;
    s16 mode = D_0046A5B1[0];
    if (*((s16 *)state) == mode && *((s16 *)(state + 2)) == D_0046A5CC[0])
        return;
    D_0044AF00[0] = 0;
    D_0044AF04[0] = 0;
    D_0044AF08[0] = 0;
    D_0044AF0C[0] = 0;
    if (force_reset != 0)
        mode = -1;
    *((s16 *)state) = mode;
    *((s16 *)(state + 2)) = (force_reset != 0) ? (-1) : (D_0046A5CC[0]);
    *((s16 *)(state + 4)) = 0;
    *((s16 *)(state + 6)) = 0;
    *((s16 *)(state + 8)) = 0;
    *((s16 *)(state + 0xA)) = 0;
    state[0xC] = 0;
    state[0xD] = 1;
    state[0x10] = -1;
    state[0x11] = -1;
    state[0x12] = 0;
    state[0x13] = 0;
    state[0x14] = 3;
    state[0x15] = 3;
    switch (D_0046A5B0[1]) {
    case 0:

    case 1:

    case 3:

    case 5:
        state[0xE] = 0;
        state[0xF] = -2;
        return;

    case 6:
        switch (D_0046A5CC[0]) {
        case 1:

        case 2:
            state[0xE] = 0;
            state[0xF] = -2;
            break;

        case 0:
            state[0xE] = 0;
            state[0xF] = 1;
            break;

        case 3:
            state[0xE] = -1;
            state[0xF] = -1;
            break;
        }

        break;

    default:
        switch (D_0046A5CC[0]) {
        case 1:
            state[0xE] = 0;
            state[0xF] = -1;
            break;

        case 2:
            state[0xE] = -1;
            state[0xF] = 1;
            break;

        case 0:
            state[0xE] = 0;
            state[0xF] = 1;
            break;

        case 3:
            state[0xE] = -1;
            state[0xF] = -1;
            break;
        }

        break;
    }
}
