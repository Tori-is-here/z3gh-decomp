#include "m2c_prelude.h"

s32 func_00145040(s32, s32, s32, s32);
s32 func_00145200(s32, s32, f32);
u32 query_render_animation_mask(void *, f32);
extern M2C_UNK D_00422D88[];
extern M2C_UNK D_00422D98[];
extern M2C_UNK D_00422DA8[];
extern M2C_UNK D_00422DB8[];
extern f32 D_0042803C;
extern u8 *g_mode_reset_word_004283C4;
extern f32 D_004960D0[];

void func_002898F0(void)
{
    s32 temp_a0;
    s32 *mode_ptr;
    s32 *new_var4;
    s32 temp_a0_2;
    u8 *clip_slot;
    u8 *moving_clock;
    s32 temp_a0_3;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_v1;
    s32 any_active;
    s32 var_s1;
    s32 var_s0;
    u8 *temp_v1_2;
    temp_v1_2 = g_mode_reset_word_004283C4;
    new_var4 = temp_v1_2 + 4;
    if (*new_var4 <= 1) {
        return;
    }
    if (*new_var4 == 2) {
        *new_var4 = 3;
        *((s32 *)(g_mode_reset_word_004283C4 + 0x40)) = 0;
    }
    if (*(mode_ptr = g_mode_reset_word_004283C4 + 4) == 6) {
        *mode_ptr = 7;
        *((s32 *)(g_mode_reset_word_004283C4 + 0x40)) = 0;
        clip_slot = g_mode_reset_word_004283C4;
        *((s32 *)(clip_slot + 0x50)) = 0;
        *((s32 *)(clip_slot + 0x48)) = D_00422DA8[*((s32 *)(g_mode_reset_word_004283C4 + 8))];
        clip_slot = g_mode_reset_word_004283C4;
        *((s32 *)(clip_slot + 0x80)) = 0;
        *((s32 *)(clip_slot + 0x78)) = D_00422DB8[*((s32 *)(g_mode_reset_word_004283C4 + 8))];
    }
    any_active = 0;
    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_v1_2 = g_mode_reset_word_004283C4 + var_s0;
        *((s32 *)(temp_v1_2 + 0x50)) += 1;
        if (query_render_animation_mask(
                (*((void ***)(*((u8 **)(g_mode_reset_word_004283C4 + 0x30)) + 0x1C)))[*((s32 *)(temp_v1_2 + 0x48))],
                *((s32 *)(temp_v1_2 + 0x50)) * D_0042803C) != 0xFF) {
            any_active = 1;
        }
        var_s0 += 0x30;
        var_s1 += 1;
    } while (var_s1 < 2);
    if (any_active == 0) {
        temp_a0 = *(mode_ptr = g_mode_reset_word_004283C4 + 4);
        switch (temp_a0) {
        case 3:
            *mode_ptr = 4;
            clip_slot = g_mode_reset_word_004283C4;
            *((s32 *)(clip_slot + 0x50)) = 0;
            *((s32 *)(clip_slot + 0x48)) = D_00422D88[*((s32 *)(g_mode_reset_word_004283C4 + 8))];
            clip_slot = g_mode_reset_word_004283C4;
            *((s32 *)(clip_slot + 0x80)) = 0;
            *((s32 *)(clip_slot + 0x78)) = D_00422D98[*((s32 *)(g_mode_reset_word_004283C4 + 8))];
            break;

        case 7:
            *mode_ptr = 1;
            *((s32 *)(g_mode_reset_word_004283C4 + 0x54)) = 1;
            *((s32 *)(g_mode_reset_word_004283C4 + 0x84)) = 1;
            break;
        }
    }
    temp_v1_2 = g_mode_reset_word_004283C4;
    if (*((s32 *)(temp_v1_2 + 0xC)) != *((s32 *)(temp_v1_2 + 0x10))) {
        *((s32 *)(g_mode_reset_word_004283C4 + 4)) = 5;
        moving_clock = g_mode_reset_word_004283C4;
        new_var4 = moving_clock + 0xC;
        temp_a0_2 = *((s32 *)(moving_clock + 0xC));
        if (temp_a0_2 >= *((s32 *)(moving_clock + 0x10))) {
            *new_var4 = *new_var4 - *((s32 *)(moving_clock + 0x1C));
            temp_a2 = *((s32 *)((temp_v1_2 = g_mode_reset_word_004283C4) + 0x10));
            if (*(new_var4 = temp_v1_2 + 0xC) <= temp_a2) {
                *new_var4 = temp_a2;
                *((s32 *)(g_mode_reset_word_004283C4 + 4)) = 4;
                func_00145200(0, 0, *D_004960D0);
                if (!(*D_004960D0 <= 0.0f)) {
                    func_00145040(0, 0, 0xF, 0);
                }
            } else {
                temp_a0_3 = *((s32 *)(temp_v1_2 + 0x40));
                *((s32 *)(temp_v1_2 + 0x40)) = temp_a0_3 + 1;
                if (temp_a0_3 % 10 == 0) {
                    func_00145200(0, 0, *D_004960D0);
                    if (!(*D_004960D0 <= 0.0f)) {
                        func_00145040(0, 0, 0xE, 0);
                    }
                    *((s32 *)(g_mode_reset_word_004283C4 + 0x40)) = 1;
                }
            }
        } else {
            *new_var4 = temp_a0_2 + *((s32 *)(moving_clock + 0x1C));
            temp_a2_2 = *((s32 *)((temp_v1_2 = g_mode_reset_word_004283C4) + 0x10));
            if (*(new_var4 = temp_v1_2 + 0xC) >= temp_a2_2) {
                *new_var4 = temp_a2_2;
                *((s32 *)(g_mode_reset_word_004283C4 + 4)) = 4;
                func_00145200(0, 0, *D_004960D0);
                if (!(*D_004960D0 <= 0.0f)) {
                    func_00145040(0, 0, 0xF, 0);
                }
            } else {
                temp_v1 = *((s32 *)(temp_v1_2 + 0x40));
                *((s32 *)(temp_v1_2 + 0x40)) = temp_v1 + 1;
                if (temp_v1 % 10 == 0) {
                    func_00145200(0, 0, *D_004960D0);
                    if (!(*D_004960D0 <= 0.0f)) {
                        func_00145040(0, 0, 0xE, 0);
                    }
                    *((s32 *)(g_mode_reset_word_004283C4 + 0x40)) = 1;
                }
            }
        }
    }
    if (*(new_var4 = g_mode_reset_word_004283C4 + 0xC) < 0) {
        *new_var4 = 0;
        *((s32 *)(g_mode_reset_word_004283C4 + 0x10)) = 0;
        *((s32 *)(g_mode_reset_word_004283C4 + 4)) = 4;
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 0xF, 0);
        }
    }
    if (*(new_var4 = g_mode_reset_word_004283C4 + 0xC) > 0xF1B30) {
        *new_var4 = 0xF1B30;
        *((s32 *)(g_mode_reset_word_004283C4 + 0x10)) = 0xF1B30;
        *((s32 *)(g_mode_reset_word_004283C4 + 4)) = 4;
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 0xF, 0);
        }
    }
}
