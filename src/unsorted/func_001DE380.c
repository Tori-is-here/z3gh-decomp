#include "m2c_prelude.h"

extern u8 *g_render_data_base;
extern void func_0022AA80(s32, s32 *);
typedef struct Record { s16 first; s16 second; s16 total; s16 best; } Record;
void func_001DE380(u8 *character)
{
    s32 event[4];
    u8 *base;
    s32 index;
    s32 count;
    Record *record;
    s32 total;
    s32 second;

    *(s32 *)(character + 0x1A28) += 1;
    base = g_render_data_base;
    if (*(s8 *)(character + 0x2015))
        index = *(s32 *)(*(u8 **)(character + 0x1358) + 0x1350);
    else
        index = *(s32 *)(character + 0x1350);
    *(s16 *)(base + index * 0x48 + 0x89C0) += 1;
    base = g_render_data_base;
    if (*(s8 *)(character + 0x2015))
        index = *(s32 *)(*(u8 **)(character + 0x1358) + 0x1350);
    else
        index = *(s32 *)(character + 0x1350);
    second = *(s16 *)(base + index * 0x48 + 0x89C0);
    if (*(s8 *)(character + 0x2015))
        index = *(s32 *)(*(u8 **)(character + 0x1358) + 0x1350);
    else
        index = *(s32 *)(character + 0x1350);
    count = *(s16 *)(base + index * 0x48 + 0x89BE);
    if (*(s8 *)(character + 0x2015))
        index = *(s32 *)(*(u8 **)(character + 0x1358) + 0x1350);
    else
        index = *(s32 *)(character + 0x1350);
    *(s16 *)(base + index * 0x48 + 0x89C2) = count = count + second;
    base = g_render_data_base;
    if (*(s8 *)(character + 0x2015))
        index = *(s32 *)(*(u8 **)(character + 0x1358) + 0x1350);
    else
        index = *(s32 *)(character + 0x1350);
    total = *(s16 *)(base + index * 0x48 + 0x89C2);
    if (*(s8 *)(character + 0x2015))
        index = *(s32 *)(*(u8 **)(character + 0x1358) + 0x1350);
    else
        index = *(s32 *)(character + 0x1350);
    record = (Record *)(base + index * 0x48 + 0x89BE);
    if (record->best < total)
        record->best = total;
    event[0] = *(s32 *)(*(u8 **)(character + 0x1354) + 0x1350);
    event[1] = *(s32 *)(character + 0x1A24) + *(s32 *)(character + 0x1A28);
    func_0022AA80(6, event);
}
