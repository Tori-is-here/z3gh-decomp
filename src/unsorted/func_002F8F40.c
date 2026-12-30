#include "m2c_prelude.h"

extern s8 D_0046A5B0[];
extern s16 D_0057E7F4[];

typedef struct { s8 used, item, variant, flags[8]; s16 param[15]; } SavedEntry; typedef struct { s32 state[3]; s16 item, variant; s8 flags[8]; s16 param[15]; } ActiveEntry;
void func_002F8F40(u8 *arg0)
{
    ActiveEntry *entry = arg0 + 0x20;
    SavedEntry *saved = D_0046A5B0 + *((s16 *)(arg0 + 0x14)) * sizeof(SavedEntry) + 0x2B5E6;
    if (saved->used == 0) {
        entry->state[0] = 0;
        entry->state[1] = 0;
        entry->state[2] = 0;
        entry->item = -1;
        entry->variant = 0;
        entry->flags[0] = 0;
        entry->flags[1] = 0;
        entry->flags[2] = 0;
        entry->flags[3] = 0;
        entry->flags[4] = 0;
        entry->flags[5] = 0;
        entry->flags[6] = 0;
        entry->flags[7] = 0;
        entry->param[0] = 0;
        entry->param[1] = 0;
        entry->param[2] = 0;
        entry->param[3] = 0;
        entry->param[4] = 0;
        entry->param[5] = 0;
        entry->param[6] = 0;
        entry->param[7] = -1;
        entry->param[8] = -1;
        entry->param[9] = -1;
        entry->param[10] = -1;
        entry->param[11] = -1;
        entry->param[12] = -1;
        entry->param[13] = -1;
        entry->param[14] = -1;
        return;
    }
    entry->state[0] = 0;
    entry->state[1] = 0;
    entry->state[2] = 0;
    entry->item = saved->item;
    entry->variant = saved->variant;
    entry->flags[0] = saved->flags[0];
    entry->flags[1] = saved->flags[1];
    entry->flags[2] = saved->flags[2];
    entry->flags[3] = saved->flags[3];
    entry->flags[4] = saved->flags[4];
    entry->flags[5] = saved->flags[5];
    entry->flags[6] = saved->flags[6];
    entry->flags[7] = saved->flags[7];
    entry->param[0] = saved->param[0];
    entry->param[1] = saved->param[1];
    entry->param[2] = saved->param[2];
    entry->param[3] = saved->param[3];
    entry->param[4] = saved->param[4];
    entry->param[5] = saved->param[5];
    entry->param[6] = saved->param[6];
    entry->param[7] = saved->param[7];
    entry->param[8] = saved->param[8];
    entry->param[9] = saved->param[9];
    entry->param[10] = saved->param[10];
    entry->param[11] = saved->param[11];
    entry->param[12] = saved->param[12];
    entry->param[13] = saved->param[13];
    entry->param[14] = saved->param[14];
    *D_0057E7F4 = -1;
}
