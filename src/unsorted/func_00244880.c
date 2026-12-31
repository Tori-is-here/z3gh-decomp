#include "m2c_prelude.h"

typedef struct Fighter {
    u8 unknown_00[0x10];
    s16 character;
    s16 costume;
} Fighter;

typedef struct Rule {
    s32 character;
    u32 costumes;
    s32 file;
    s32 effect;
} Rule;

typedef struct FileInfo {
    u8 unknown_00[0x10];
    s32 size;
} FileInfo;

typedef struct Resource {
    u8 unknown_00[8];
    FileInfo *info;
} Resource;

typedef struct Work {
    u8 unknown_0000[0x114C];
    Resource *effects[2];
} Work;

typedef struct Render {
    u8 unknown_0000[0x8918];
    s32 count;
} Render;

extern Work *D_00427A04;
extern Render *g_render_data_base;
extern Rule D_00408A70[];
extern s32 D_00541CC0[];
extern u8 D_00541CE0[];
extern void *memset(void *, s32, u32);
extern Fighter *func_0021EA30(s32);
extern Resource *func_00258CC0(s32);
extern s32 queue_file_read_by_id(s32, s32, s32);

s32 func_00244880(void)
{
    Work *work = D_00427A04;
    s32 result = 0;
    s32 i;

    memset(D_00541CE0, 0, 0x640);
    for (i = 0; i < g_render_data_base->count; i++) {
        s32 file = -1;
        s32 effect = -1;

        s32 j = 0;
        Fighter *fighter = func_0021EA30(i);

        for (; D_00408A70[j].character != -1; j++) {
            if (fighter->character == D_00408A70[j].character &&
                ((1 << fighter->costume) & D_00408A70[j].costumes)) {
                if (D_00408A70[j].file != -1)
                    file = D_00408A70[j].file;
                if (D_00408A70[j].effect != -1)
                    effect = D_00408A70[j].effect;
                break;
            }
        }
        if (effect != -1)
            work->effects[i] = func_00258CC0(effect);
        else
            work->effects[i] = func_00258CC0(0);
        if (work->effects[i] != 0)
            result = work->effects[i]->info->size;
        if (file != -1)
            D_00541CC0[i] = queue_file_read_by_id(file, 0, 1);
        if (D_00541CC0[i] != 0)
            result = D_00541CC0[i];
    }
    return result;
}
