#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Obj_002F03A0_a0 Obj_002F03A0_a0;
typedef struct Obj_00307F10_a0 Obj_00307F10_a0;
typedef struct Obj_00307F10_a0_30 Obj_00307F10_a0_30;

/* 0x34 bytes; used by 1 functions; e.g. arg:00307F10:arg0 */
struct Obj_00307F10_a0 {
    u8 pad_0[0x1c];
    s8 * unk_1C; /* 0x1c */
    u8 pad_20[0x10];
    Obj_00307F10_a0_30 * unk_30; /* 0x30 */
};

/* 0x30 bytes; used by 1 functions; e.g. arg:00307F10:arg0>0x30 */
struct Obj_00307F10_a0_30 {
    u8 pad_0[0x10];
    Obj_002F03A0_a0 * unk_10; /* 0x10 */
    u8 pad_14[0x2];
    s8 unk_16; /* 0x16 */
    s8 unk_17; /* 0x17 */
    s8 unk_18; /* 0x18 */
    s8 unk_19; /* 0x19 */
    s8 unk_1A; /* 0x1a */
    s8 unk_1B; /* 0x1b */
    s8 unk_1C; /* 0x1c */
    s8 unk_1D; /* 0x1d */
    u8 pad_1E[0xa];
    s32 unk_28; /* 0x28 */
    s32 unk_2C; /* 0x2c */
};

M2C_UNK func_002F08C0();
s64 func_002FA910();
s64 func_002FA920();
u8 * func_002FA930();
M2C_UNK func_002FAA30();
M2C_UNK func_00313190();
extern s16 D_00422B30[];
extern s8 D_0046A5D0[];
extern s8 D_0046A5D2[];
extern void func_003136B0();
extern void func_003137A0();

void func_00313870(Obj_00307F10_a0 *arg0)
{
    Obj_00307F10_a0_30 *temp_s1;
    s64 temp_a0;
    s8 *var_v1;
    u8 *temp_v0;
    temp_s1 = arg0->unk_30;
    func_00313190(temp_s1);
    temp_v0 = func_002FA930(temp_s1->unk_10);
    temp_s1->unk_16 = *(((s8 *)temp_v0) + 0x11);
    temp_s1->unk_17 = *(((s8 *)temp_v0) + 0x12);
    temp_s1->unk_18 = *(((s8 *)temp_v0) + 0x13);
    temp_s1->unk_19 = *(((s8 *)temp_v0) + 0x14);
    temp_s1->unk_1A = *(((s8 *)temp_v0) + 0x15);
    temp_s1->unk_1B = *(((s8 *)temp_v0) + 0x16);
    temp_s1->unk_1C = *(((s8 *)temp_v0) + 0x17);
    temp_s1->unk_1D = *(((s8 *)temp_v0) + 0x10);
    temp_s1->unk_28 = *((s32 *)temp_v0);
    temp_s1->unk_2C = *((s32 *)(temp_v0 + 4));
    if (func_002FA920(temp_s1->unk_10) << 0x30 >> 0x30 >= 4) {
        temp_a0 = func_002FA910(temp_s1->unk_10) << 0x30 >> 0x30;
        switch (temp_a0) {
        case -1:
            return;

        case 0:
            func_002FAA30(temp_s1->unk_10);
            var_v1 = &func_003137A0;
            if (var_v1 == 0)
                var_v1 = 0;
            else
                var_v1 = &func_003137A0;
            arg0->unk_1C = var_v1;
            break;

        case 1:
            *D_0046A5D0 = *(D_00422B30 + *((s16 *)(temp_v0 + 0xC)));
            *D_0046A5D2 = 0;
            func_002F08C0();
            arg0->unk_1C = checked_callback(func_003136B0);
            break;
        }
    }
}
