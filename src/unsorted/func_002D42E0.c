#include "m2c_prelude.h"

M2C_UNK record_character_animation_status_event();
extern void (*D_0040F700[])(void);
extern void *g_render_data_base;
extern void *D_004284E8;

void func_002D42E0(void) {
    s32 temp_v0;
    void *temp_s0;

    temp_s0 = D_004284E8;
    if (M2C_FIELD(g_render_data_base, s32 *, 0x892C) == 0) {
        temp_v0 = M2C_FIELD(temp_s0, s32 *, 8);
        if (temp_v0 >= 0) {
            D_0040F700[temp_v0]();
        }
        M2C_FIELD(temp_s0, f32 *, 0x1C) = (f32) M2C_FIELD(temp_s0, f32 *, 0x18);
        M2C_FIELD(temp_s0, f32 *, 0x18) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x18) + M2C_FIELD(g_render_data_base, f32 *, 0x8930));
        record_character_animation_status_event(0, 0);
    }
}
