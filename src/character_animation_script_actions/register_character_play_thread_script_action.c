#include "m2c_prelude.h"

u8 * register_tcb();
M2C_UNK retire_tcb_record();
extern M2C_UNK func_001CC160[];
extern u8 D_004208C0[];
extern u8 *D_00428160;
extern void update_character_animation_play_thread();

s32 register_character_play_thread_script_action(u8 **arg0, u8 *arg1)
{
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    u8 *temp_a0;
    u8 *temp_a2;
    u8 *temp_v0;
    u8 *temp_v1;
    s32 index;
    temp_a2 = M2C_FIELD(arg1, u8 **, 0x2C);
    temp_s0 = M2C_FIELD(temp_a2, s32 *, 0);
    temp_s1 = M2C_FIELD(temp_a2, s32 *, 4);
    index = M2C_FIELD(temp_a2, s32 *, 0xC) * 4;
    temp_s2 =
        M2C_FIELD(index + ((s32)D_00428160), s32 *, 0x8974) + M2C_FIELD(temp_a2, s32 *, 8) * 0x680 + 0x650;
    temp_v0 = register_tcb(func_001CC160, 0, M2C_FIELD(*arg0, s32 *, 0x10), M2C_FIELD(*arg0, s32 *, 0x14),
                           M2C_FIELD(*arg0, s32 *, 0x18), D_004208C0);
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
    M2C_FIELD(temp_v0, f32 *, 0x34) = temp_s0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0x38) = &update_character_animation_play_thread;
    M2C_FIELD(temp_v0, s32 *, 0x3C) = temp_s2;
    M2C_FIELD(temp_v0, s32 *, 0x40) = temp_s1;
    temp_a0 = temp_v0 + 0x30;
    temp_v1 = D_00428160;
    if (M2C_FIELD(temp_v1, s32 *, 0x892C) == 0) {
        M2C_FIELD(temp_v0, s32 *, 0x30) = M2C_FIELD(temp_v0, s32 *, 0x30) + 1;
        if (!(M2C_FIELD(temp_v0, s32 *, 0x30) * M2C_FIELD(temp_v1, f32 *, 0x8930) <
              M2C_FIELD(temp_a0, f32 *, 4))) {
            M2C_FIELD(temp_a0, M2C_UNK(**)(u8 *), 8)(temp_v0);
            retire_tcb_record(temp_v0);
        }
    }
    return 1;
}
