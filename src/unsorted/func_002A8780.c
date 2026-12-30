#include "m2c_prelude.h"

M2C_UNK func_00289150();
s32 func_00289170();
M2C_UNK func_002891A0();
M2C_UNK func_00289280();
M2C_UNK func_002ED860();
s32 queue_file_read_by_id();
s32 register_tcb(void (*)(void), s32, s32, s32, s32, void *);
M2C_UNK retire_tcb_record();
extern u8 *D_00428480;
extern void func_002AF280(void);
extern u8 D_00426140[];

extern s32 D_004284AC;
extern s32 D_004284A8; extern void func_002AF4F0(void); extern char D_00426130[];
void func_002A8780(void)
{
    s32 temp_s1;
    s32 offset;
    u16 temp_a0;
    u8 *temp_s0;
    u8 *temp_s0_2;
    temp_s0 = D_00428480;
    if (*((s32 *)(temp_s0 + 0xFC)) >= *((s32 *)(temp_s0 + 0xF8)) && func_00289170() >= 8) {
        func_002891A0();
        retire_tcb_record(*((s32 *)(temp_s0 + 8)));
        *((s32 *)(temp_s0 + 8)) = 0;
        temp_s0_2 = D_00428480;
        *((s32 *)(temp_s0_2 + 0x14)) = 0x40000002;
        temp_a0 = *((s32 *)(temp_s0_2 + 0x14));
        switch (temp_a0) {
        case 0:

        case 2:

        case 4:
            D_004284AC = 0;
            D_004284A8 = register_tcb(func_002AF4F0, 0, 0xA000, 0x4000, 0, D_00426130);
            func_002ED860(0x3000, 0);

        case 1:

        case 5:
            *((s32 *)(temp_s0_2 + 0x6C)) = queue_file_read_by_id(0x107A4, 0, 0);
            *((s32 *)(temp_s0_2 + 0x70)) = queue_file_read_by_id(0x107A5, 0, 0);
            *((s32 *)(temp_s0_2 + 8)) = register_tcb(func_002AF280, 0, 0xB000, 0x4000, 0, D_00426140);
            break;
        }

        *((s32 *)(temp_s0_2 + 0x98)) = 0;
    } else if (func_00289170() >= 8) {
        offset = *((s32 *)(temp_s0 + 0xFC)) * 4;
        offset += (s32)temp_s0;
        temp_s1 = *((s32 *)(offset + 0x100));
        func_002891A0();
        func_00289280(0x9500, temp_s1, 1, 0x11403000);
        offset = *((s32 *)(temp_s0 + 0xFC)) * 4;
        offset += (s32)temp_s0;
        func_00289150(*((s32 *)(offset + 0x110)));
        *((s32 *)(temp_s0 + 0xFC)) = *((s32 *)(temp_s0 + 0xFC)) + 1;
        return;
    }
}
