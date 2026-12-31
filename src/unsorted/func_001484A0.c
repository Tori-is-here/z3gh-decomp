#include "m2c_prelude.h"

typedef struct DisplaySetting {
    u64 pmode, smode2, dispfb, display, bgcolor;
} DisplaySetting;

typedef struct DisplayBuffers {
    DisplaySetting settings[2];
    u8 unknown_50[0x10];
    u8 first_offset[0x80];
    u8 first_half_offset[0xF0];
    u8 second_offset[0x80];
    u8 second_half_offset[0x80];
} DisplayBuffers;

typedef struct PacketA {
    u8 unknown_00[2];
    u16 left;
    u8 unknown_04[0x1E];
    u16 right;
    u8 unknown_24[0x1C];
} SmallStrip;

typedef struct PacketB {
    u8 unknown_00[0x12];
    u16 left;
    u8 unknown_14[0x1E];
    u16 right;
    u8 unknown_34[0x3E];
    u16 second_left;
    u8 unknown_74[0x1E];
    u16 second_right;
    u8 unknown_94[0x2C];
} LargeStrip;

extern volatile s32 D_0042802C;
extern s32 D_00428030;
extern volatile s32 D_00428034, D_00428038;
extern volatile s8 D_00428064, D_00428068, D_0042806C;
extern volatile s32 D_00428070, D_00428048, D_0042804C;
extern s32 D_00428058, D_00428054, D_00428050;
extern volatile s16 D_00436084[], D_00436090[];
extern volatile s32 D_00428130[2];
extern s8 D_00428078, D_0042807C, D_00428080, D_00428088;
extern u32 D_00428098;
extern u32 D_004280A4;
extern u8 D_00436540[], D_00412660[], D_00412680[];
extern void func_00159458(s32);
extern void func_0010A1C0(s32);
extern void func_0010B128(s32);
extern void sceGsSetHalfOffset_00101230(void *, s16, s16, s16);
extern void set_centered_gs_xyoffset(void *, s16, s16, s16);
extern void sceGsSwapDBuffDc_00101808(void *, s32);

static inline void signal_frame(void)
{
    D_00428070++;
    if (D_00428048 != 0) {
        func_00159458(0);
    } else {
        func_0010A1C0(D_0042804C);
        func_0010B128(D_0042804C);
    }
}

void func_001484A0(void)
{
    DisplayBuffers *buffers;
    void *offset;

    D_0042802C = (s32)(((*(volatile u64 *)0x12001000 >> 13) & 1) ^ 1);
    if (D_00428038-- > 0 || D_00428064 == 0) {
        if (D_00428064 != 0) {
        wait:
            signal_frame();
        }
        return;
    }
    if (D_00428058 & (D_0042802C + 1)) {
        goto wait;
    }
    if (D_00428068 != 0) {
        if (D_00436084[0] == 0 && D_00436090[0] == 0 && D_00428130[0] < 0 && D_00428130[1] < 0) {
            buffers = (DisplayBuffers *)((u32)D_00436540 | 0x20000000);
            if (D_00428088 == 0) {
                if (D_0042807C != 0 && D_00428080 != 0) {
                    u8 *strip = (u8 *)((u32)D_00412680 | 0x20000000);
                    s32 left = D_00428054;
                    s32 right = 16 - left;
                    u16 a, b, c, d;
                    u32 count;
                    if (D_0042802C == 0) {
                        left += 16;
                        right += 16;
                    }
                    a = left;
                    b = (D_00428098 << 4) + (u32)left;
                    c = right;
                    d = (D_00428098 << 4) + (u32)right;
                    if (D_00428050 != 0) {
                        LargeStrip *large;
                        strip += 0xB0;
                        large = (LargeStrip *)strip;
                        for (count = D_004280A4 >> 6; count != 0; count--, large++) {
                            large->left = a;
                            large->right = b;
                            large->second_left = c;
                            large->second_right = d;
                        }
                    } else {
                        SmallStrip *small;
                        strip += 0xD0;
                        small = (SmallStrip *)strip;
                        for (count = D_004280A4 >> 6; count != 0; count--, small++) {
                            small->left = a;
                            small->right = b;
                        }
                    }
                }
                *(volatile u32 *)0x1000A010 = 0;
                *(volatile u32 *)0x1000A020 = 0;
                *(volatile u32 *)0x1000A030 = (u32)D_00412660;
                *(volatile u32 *)0x1000E010 = 4;
                asm volatile { sync }
                *(volatile u32 *)0x1000A000 = 0x145;
                asm volatile { sync }
            }
            D_00428030 ^= 1;
            D_00428038 = D_00428034;
            if (D_00428078 != 0) {
                void *first;
                if (D_00428030 != 0) {
                    first = buffers->second_offset;
                    offset = buffers->second_half_offset;
                } else {
                    first = buffers->first_offset;
                    offset = buffers->first_half_offset;
                }
                sceGsSetHalfOffset_00101230(first, 0x800, 0x800, D_0042802C);
                set_centered_gs_xyoffset(offset, 0x800, 0x800, D_0042802C);
            }
            sceGsSwapDBuffDc_00101808(buffers, D_00428030);
            {
                DisplaySetting *setting = &buffers->settings[D_00428030];
                *(volatile u64 *)0x12000070 = setting->dispfb;
                *(volatile u64 *)0x12000080 = setting->display;
                *(volatile u64 *)0x12000000 = setting->pmode;
            }
            asm volatile { sync }
        } else {
            D_0042806C = 1;
        }
        D_00428068 = 0;
    }
    if (D_00428064 != 0) {
        signal_frame();
    }
}
