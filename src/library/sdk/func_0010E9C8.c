#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} Entry;

extern Entry D_0042C5C0[];
extern s32 D_003A30C8;

void _sceFsIobSemaMK(void);
s32 WaitSema(s32);
s32 SignalSema(s32);

Entry *func_0010E9C8(void)
{
    Entry *entry;

    _sceFsIobSemaMK();
    WaitSema(D_003A30C8);
    for (entry = D_0042C5C0; entry < &D_0042C5C0[32]; entry++)
        if (entry->unknown_04 == 0) {
            entry->unknown_04 = 0x10000000;
            SignalSema(D_003A30C8);
            return entry;
        }
    SignalSema(D_003A30C8);
    return NULL;
}
