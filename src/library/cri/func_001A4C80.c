#include "common.h"

typedef enum Mode { MODE_0, MODE_1 } Mode;
typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Entry;

typedef struct Object {
    u8 pad_00[0x8];
    Entry entry;
} Object;

void func_001A4C80(Object *arg0, void **arg1, Mode *arg2)
{
    Entry *entry = &arg0->entry;

    if (entry->unknown_00 != 1) {
        *arg1 = 0;
        *arg2 = 0;
    } else {
        *arg1 = (void *)entry->unknown_04;
        *arg2 = entry->unknown_08;
    }
}
