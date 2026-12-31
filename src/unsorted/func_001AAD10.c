#include "m2c_prelude.h"

typedef struct Pad {
    u8 unknown_000[0x434];
    s16 history[4];
    s8 position;
    s8 count;
} Pad;

s32 func_001AAD10(Pad *pad, s16 direction)
{
    s32 result = 0;
    s16 index;
    s16 value;
    s32 matches;

    if (pad->count < 4)
        return 0;
    switch (direction) {
    case 0x100:
        index = pad->position;
        value = pad->history[index];
        for (matches = 0; matches < 3; matches++) {
            index = (index + 1) & 3;
            value = (value + 1) & 3;
            if (pad->history[index] != value)
                break;
        }
        if (matches == 3)
            result = 0x200;
        break;
    case 0x200:
        index = pad->position;
        value = pad->history[index];
        for (matches = 0; matches < 3; matches++) {
            index = (index + 3) & 3;
            value = (value + 3) & 3;
            if (pad->history[index] != value)
                break;
        }
        if (matches == 3)
            result = 0x100;
        break;
    }
    if (result != 0)
        pad->count = 0;
    return result;
}
