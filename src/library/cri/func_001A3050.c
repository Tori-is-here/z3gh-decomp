#include "common.h"

typedef struct Entry {
    u8 pad_00[0x27];
    u8 unknown_27;
} Entry;

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
} Object;

Entry *func_001A2948(Object *, s32);
s32 func_001A3188(s32, Entry *);

s32 func_001A3050(Object *arg0, u8 arg1, s32 *arg2)
{
    Entry *entry = func_001A2948(arg0, arg1);

    if (entry == NULL)
        return 0;
    if (func_001A3188(arg1, entry) == 0)
        return 0;
    if (arg0->unknown_0C < 0xD2)
        return 0;
    *arg2 = entry->unknown_27;
    return 1;
}
