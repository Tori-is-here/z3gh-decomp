#include "m2c_prelude.h"

M2C_UNK func_002BD930();
s32 func_002C8670();
M2C_UNK func_002E7A60();
M2C_UNK func_002E83A0();
M2C_UNK func_002E84B0();
M2C_UNK func_002ED860();
u8 *allocate_pool_block();
M2C_UNK memset_00125858();
s32 queue_file_read_by_id();
extern M2C_UNK D_00426B08[];
extern u8 *g_mode_reset_word_00428500;
extern s16 D_004960C4[];
typedef struct Settings { u8 pad[0x2C]; s16 selection; u8 pad2[2]; f32 values[3]; } Settings;
extern Settings D_00496098[];
extern void func_002E1790();

static inline void set_values(u8 *p, Settings *base) {
    *(s32 *)(p + 0x434) = (s32)(255.0f * base->values[1]);
    *(s32 *)(p + 0x438) = (s32)(255.0f * base->values[2]);
    *(u8 **)(p + 0x41C) = (u8 *)base->values;
}

extern void func_00294360();
void func_002EAD70(void)
{
    Settings **new_var;
    u8 *temp_s0;
    u8 *p;
    u8 *q;
    Settings *base;
    s32 *a;
    s32 *b;
    g_mode_reset_word_00428500 = allocate_pool_block(0x4c0, 0, D_00426B08, 0x783);
    memset_00125858(g_mode_reset_word_00428500, 0, 0x4c0);
    temp_s0 = g_mode_reset_word_00428500;
    *((s32 *)temp_s0) = queue_file_read_by_id(0x1080D, 0, 0);
    *((s32 *)(temp_s0 + 4)) = queue_file_read_by_id(0x1080E, 0, 0);
    *((s32 *)(temp_s0 + 0x368)) = func_002C8670(0x107CF, 0x5010, 0);
    *((s32 *)(temp_s0 + 0x36c)) = func_002C8670(0x107CC, 0x5020, 0);
    *((s32 *)(temp_s0 + 0x10)) = 0;
    *((s32 *)(temp_s0 + 0x14)) = 0;
    q = g_mode_reset_word_00428500;
    *((s32 *)(q + 8)) = queue_file_read_by_id(0x30067, 0, 0);
    func_002BD930();
    func_002ED860(0xF000, 0);
    func_002E84B0();
    func_002E83A0();
    base = D_00496098;
    new_var = &base;
    *((s16 *)(g_mode_reset_word_00428500 + 0x448)) = *D_004960C4;
    p = g_mode_reset_word_00428500;
    a = (s32 *)(p + 0x434);
    b = (s32 *)(p + 0x438);
    set_values(p, *new_var);
    *((s32 **)(p + 0x420)) = a;
    *((s32 **)(p + 0x424)) = b;
    *((s32 *)(p + 0x428)) = 2;
    *((s32 *)(p + 0x42C)) = 0x100;
    *((s32 *)(p + 0x430)) = 0x100;
    *((void (**)(void))(temp_s0 + 0x398)) = func_002E1790;
    *((f32 *)(temp_s0 + 0x3b4)) = -95.0f;
    *((s32 *)(temp_s0 + 0x3D0)) = 0;
    func_002E7A60(0x100, 2, b, a);
    func_00294360();
}
