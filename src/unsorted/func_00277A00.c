#include "m2c_prelude.h"
typedef struct { s16 id; s16 offset; } Entry;
typedef struct { s64 mask; u8 pad[5]; u8 limit; u8 rest[26]; } Info;
extern Entry D_0040BF80[];
extern void *D_004283A8;
extern Info D_00496120[];
extern u8 D_00543D20[];
unsigned int func_00277A00(void)
{
    u8 *data = *((u8 **)(((u8 *)D_004283A8) + 0x54));
    Info *infos = D_00496120;
    s32 result = -1;
    s32 best = -1;
    s32 min = 10;
    s32 i = 0;
    Entry *entry = D_0040BF80;
    s64 mask = *((s64 *)(D_00543D20 + *((s32 *)(((u8 *)D_004283A8) + 0x50)) * 0xD6C0));
    do {
        s16 id;
        Info *info;
        s32 value;
        if (data[entry->offset] == 0) {
            break;
        }
        id = entry->id;
        info = &infos[id];
        if (info->mask && !(mask & info->mask)) {
            break;
        }
        value = data[id];
        if (!value) {
            result = D_0040BF80[i].id;
            break;
        }
        if (value < info->limit && value < min) {
            best = id;
            min = value;
        }
        i++;
        entry++;
    } while (i < 79);
    if (result > 0) {
        return result;
    }
    if (best > 0) {
        return best;
    } else {
        best = -1;
    }
    return best;
}
