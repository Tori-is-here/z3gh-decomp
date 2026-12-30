#include "m2c_prelude.h"
typedef struct Obj_0027F8B0_a0 Obj_0027F8B0_a0;
typedef struct Obj_0027F8B0_a0_38 Obj_0027F8B0_a0_38;

/* 0x3c bytes; used by 1 functions; e.g. arg:0027F8B0:arg0 */
struct Obj_0027F8B0_a0 {
    u8 pad_0[0x34];
    s8 unk_34; /* 0x34 */
    s8 unk_35; /* 0x35 */
    u8 pad_36[0x2];
    Obj_0027F8B0_a0_38 * unk_38; /* 0x38 */
};

/* 0x44 bytes; used by 1 functions; e.g. arg:0027F8B0:arg0>0x38 */
struct Obj_0027F8B0_a0_38 {
    s32 unk_0; /* 0x0 */
    s32 unk_4; /* 0x4 */
    u8 pad_8[0x30];
    s8 * unk_38; /* 0x38 */
    u8 pad_3C[0x4];
    f32 unk_40; /* 0x40 */
};

/* Warning: missing "jr $ra" in last block of func_002849B0 (.L0027F9D8). */

M2C_UNK func_0026D090();
s64 func_00282AF0();
M2C_UNK func_002831D0();
M2C_UNK func_00283B30();
M2C_UNK func_00285680();
M2C_UNK func_002C1390();
M2C_UNK append_render_queue_record();
extern f32 D_0042803C;

void func_002849B0(Obj_0027F8B0_a0 *arg0)
{
    s8 *new_var;
    Obj_0027F8B0_a0_38 *temp_s0;
    f32 temp_f1;
    u8 *temp_a0;
    s32 temp_a0_2;
    temp_s0 = arg0->unk_38;
    temp_f1 = temp_s0->unk_40;
    new_var = (s8 *)(((u8 *)arg0) + 0x30);
    if (!(temp_f1 <= 0.0f)) {
        temp_s0->unk_40 = temp_f1 - D_0042803C;
        func_00283B30(temp_s0);
        *((f32 *)(temp_s0->unk_38 + 0x5C)) = (60.0f - temp_s0->unk_40) / 60.0f;
        append_render_queue_record(temp_s0->unk_38);
        return;
    }
    if (func_00282AF0(temp_s0->unk_0) << 0x38 >> 0x38 != 8) {
        return;
    }
    if (func_00282AF0(temp_s0->unk_4) << 0x38 >> 0x38 == 8) {
        switch ((s8)new_var[4]) {
        case 0:
            func_0026D090(0, new_var[5]);
            break;

        case 1:
            func_002C1390(0, 0);
            break;
        }

        temp_a0 = (u8 *)temp_s0->unk_0;
        if (temp_a0 != 0) {
            func_002831D0(temp_a0);
            temp_s0->unk_0 = 0;
        }
        temp_a0_2 = temp_s0->unk_4;
        if (temp_a0_2 != 0) {
            func_002831D0(temp_a0_2);
            temp_s0->unk_4 = 0;
        }
        func_00285680();
    }
}
