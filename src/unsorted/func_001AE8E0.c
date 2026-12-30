#include "m2c_prelude.h"

typedef struct { u8 pad[0x13A4]; s16 h; u8 pad2[0x1AC4 - 0x13A6]; s32 w; u8 pad3[0x2030 - 0x1AC8]; } Ent;
void update_character_completion_state(Ent *p);
extern u8 *g_render_data_base;

s32 func_001AE8E0(void)
{
    s32 i;
    u8 *base;
    Ent *arr;
    base = g_render_data_base;
    arr = (Ent *)(base + 0x830);
    for (i = 0; i < *((s32 *)(base + 0x8918)); i++) {
        update_character_completion_state(&arr[i]);
    }

    if (*((s8 *)(base + 0x8AF1)) > 0) {
        *((s32 *)(base + 0x893C)) = 4;
        *((s32 *)(base + 0x8940)) = *((s8 *)(base + 0x8AF1)) - 1;
        *((s32 *)(base + 0x8944)) = arr[*((s32 *)(base + 0x8940))].h;
        arr[1 - *((s32 *)(base + 0x8940))].w = 0;
        *((s8 *)(base + 0x8AF1)) = -(*((s8 *)(base + 0x8AF1)));
        return 1;
    }
    return 0;
}
