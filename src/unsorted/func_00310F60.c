#include "m2c_prelude.h"

typedef struct Menu { u8 unknown_00[0x14]; s32 count; s32 items[3]; s32 cursor; u8 unknown_28[0xCC]; u8 *sheet; } Menu;
extern Menu *g_mode_reset_word_0042855C;
extern void func_00310A70(f32 *, f32 *, u8 *, s32, s32);
static inline void set_vector(f32 *vector, f32 x, f32 y, f32 z, f32 w)
{
    vector[0] = x;
    vector[1] = y;
    vector[2] = z;
    vector[3] = w;
}
void func_00310F60(void)
{
    Menu *menu = g_mode_reset_word_0042855C;
    f32 position[4];
    f32 color[4];
    s32 i;

    switch (menu->count) {
    case 1:
        set_vector(position, 320.0f, 360.0f, 0.0f, 1.0f);
        break;
    case 2:
        set_vector(position, 320.0f, 342.5f, 0.0f, 1.0f);
        break;
    case 3:
        set_vector(position, 320.0f, 325.0f, 0.0f, 1.0f);
        break;
    }
    for (i = 0; i < menu->count; i++) {
        if (menu->items[i] != -1) {
            if (i != menu->cursor)
                set_vector(color, 0.5f, 0.5f, 0.5f, 1.0f);
            else
                set_vector(color, 1.0f, 1.0f, 1.0f, 1.0f);
            func_00310A70(position, color, menu->sheet, menu->items[i], 0x700000 + i * 0x500);
            position[1] += 35.0f;
        }
    }
}
