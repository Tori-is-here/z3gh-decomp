#include "common.h"

const s8 *func_001A2580(const s8 *arg0, s32 *arg1)
{
    s32 value = 0;
    s32 letter;

    while ((letter = *arg0) != 0x2E && letter != 0x20 && letter != 0) {
        if (letter < 0x30 || letter > 0x39)
            break;
        arg0++;
        value = value * 10 + letter - 0x30;
    }
    *arg1 = value;
    return arg0;
}
