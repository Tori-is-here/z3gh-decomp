#include "m2c_prelude.h"
#include "task_callback.h"
extern u8 D_00543C90[], D_00543CC0[];

void func_001F3580(void);
void func_001F3590(void);
s32 func_002943F0(s32, s32, s32, s32, s32, s32, s32, void *, s32);
void func_002ECE80(u8 *);
void func_002ECFA0(u8 *);
void func_002ED0B0();
void func_002ED260();

extern void func_002ECD60(void *);
void func_002ED320(u8 *arg0)
{
    u32 temp_v1;
    u8 *temp_s0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    temp_s0 = arg0 + 0x30;
    if (M2C_FIELD(arg0, s32 *, 0x5C) != 0) {
        temp_v1 = M2C_FIELD(temp_s0, u32 *, 0x1C);
        switch (temp_v1) {
        case 0:
            func_001F3580();
            if (func_002943F0(0, M2C_FIELD(temp_s0, s32 *, 0xC), 0, 0, M2C_FIELD(temp_s0, s32 *, 0x10),
                             M2C_FIELD(temp_s0, s32 *, 0x14), 0, 0, 0x1F) != 0) {
                set_task_callback(arg0, func_002ED260);
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                break;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            func_001F3590();
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            set_task_callback(arg0, func_002ED320);
            break;

        case 1:
            func_001F3580();
            if (func_002943F0(3, M2C_FIELD(temp_s0, s32 *, 0xC), 0, 0, 0, 0, 0, 0, 0x1F) != 0) {
                set_task_callback(arg0, func_002ED260);
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                break;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            func_001F3590();
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            set_task_callback(arg0, func_002ED320);
            break;

        case 4:
            func_001F3580();
            if (func_002943F0(5, M2C_FIELD(temp_s0, s32 *, 0xC), M2C_FIELD(temp_s0, s32 *, 0x20),
                             M2C_FIELD(temp_s0, s32 *, 0x28), 0, 0, 0,
                             (void *)(D_00543C90 + M2C_FIELD(temp_s0, s32 *, 0x20) * 0xD6C0U + 0x30U),
                             0x1D) == 1) {
                set_task_callback(arg0, func_002ED260);
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                break;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            func_001F3590();
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            set_task_callback(arg0, func_002ED320);
            break;

        case 5:
            func_001F3580();
            if (func_002943F0(8, M2C_FIELD(temp_s0, s32 *, 0xC), 0, M2C_FIELD(temp_s0, s32 *, 0x28), 0, 0, 0,
                             D_00543CC0, 0x1E) == 1) {
                set_task_callback(arg0, func_002ED0B0);
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                break;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            func_001F3590();
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            set_task_callback(arg0, func_002ED320);
            break;

        case 2:
            func_002ECFA0(arg0);
            break;

        case 3:
            func_001F3580();
            if (func_002943F0(3, M2C_FIELD(temp_s0, s32 *, 0xC), 0, 0, 0, 0, 0, 0, 0x1F) != 0) {
                set_task_callback(arg0, func_002ED260);
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                break;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            func_001F3590();
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            set_task_callback(arg0, func_002ED320);
            break;

        case 6:
            func_002ECE80(arg0);
            break;

        case 7:
            func_001F3580();
            if (func_002943F0(7, M2C_FIELD(temp_s0, s32 *, 0xC), 0, 0, 0, 0, 0, 0, 0x1F) != 0) {
                set_task_callback(arg0, func_002ED260);
                M2C_FIELD(temp_s0, s32 *, 0x18) = 2;
                break;
            }
            M2C_FIELD(temp_s0, s32 *, 0x18) = 3;
            M2C_FIELD(temp_s0, s32 *, 0x2C) = 0;
            set_task_callback(arg0, func_002ED320);
            func_001F3590();
            break;

        case 8:
            func_002ECD60(arg0);
            break;
        }
    }
}
