#include "m2c_prelude.h"
typedef struct Entry { u8 unknown_00[0x34]; s16 count; u8 unknown_36[0x4A]; } Entry;
typedef struct Work { u8 unknown_00[0x20]; s32 number; u8 unknown_24[4]; s16 count; } Work;
extern Entry *D_00427A54;
extern void func_002458E0(s32);
void func_00248130(Work *work)
{
    Entry *entry = &D_00427A54[work->number];

    if (work->count < 8)
        entry->count = work->count;
    func_002458E0(work->number);
}
