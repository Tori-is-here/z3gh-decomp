#include "m2c_prelude.h"
typedef struct Obj_0024E440_a0 Obj_0024E440_a0;
typedef struct Obj_0024E440_a0_C Obj_0024E440_a0_C;

/* 0x58 bytes; used by 1 functions; e.g. arg:0024E440:arg0 */
struct Obj_0024E440_a0 {
    u8 pad_0[0x8];
    s8 * unk_8; /* 0x8 */
    Obj_0024E440_a0_C * unk_C; /* 0xc */
    u8 pad_10[0x44];
    s32 unk_54; /* 0x54 */
};
typedef char dbz_size_check_Obj_0024E440_a0[1 - 2 * (sizeof(Obj_0024E440_a0) != 0x58)];

/* 0x24 bytes; used by 1 functions; e.g. arg:0024E440:arg0>0xc */
struct Obj_0024E440_a0_C {
    u8 pad_0[0x20];
    s16 unk_20; /* 0x20 */
    s16 unk_22; /* 0x22 */
};
typedef char dbz_size_check_Obj_0024E440_a0_C[1 - 2 * (sizeof(Obj_0024E440_a0_C) != 0x24)];


M2C_UNK func_0020C300();
M2C_UNK func_0020C3C0();
s32 func_0020D360();
s32 func_0020D630();
M2C_UNK dispatch_descriptor_record_phase_callbacks();
M2C_UNK set_resource_translation_context();

void func_00253390(Obj_0024E440_a0 *arg0) {
    Obj_0024E440_a0_C *temp_s1;
    s32 temp_s0;
    s32 temp_s0_2;

    temp_s1 = arg0->unk_C;
    temp_s0 = M2C_FIELD(arg0->unk_8, s32 *, 0x1350);
    temp_s0_2 = func_0020D630(temp_s0, temp_s1->unk_20, temp_s1->unk_22);
    set_resource_translation_context(temp_s0_2, func_0020D360(temp_s0, temp_s1->unk_20, temp_s1->unk_22));
    if (arg0->unk_54 != 0) {
        func_0020C3C0(0);
        dispatch_descriptor_record_phase_callbacks(arg0->unk_54);
        func_0020C300();
    }
}
