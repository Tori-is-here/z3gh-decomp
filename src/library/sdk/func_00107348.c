#include "common.h"

typedef struct System {
    s32 done;
    u8 pad_004[0xA4];
    s32 unknown_A8;
    s32 unknown_AC;
    s32 unknown_B0;
    s32 unknown_B4;
    s32 unknown_B8;
    s32 unknown_BC;
    u8 pad_0C0[0x28];
    s32 unknown_E8;
    s32 unknown_EC;
    u8 pad_0F0[0x94];
    s32 unknown_184;
    u8 pad_188[0x6AC];
    s32 unknown_834;
    u8 pad_838[0x20];
    s32 unknown_858;
    u8 pad_85C[0x1C];
    s32 unknown_878;
} System;

typedef struct Mpeg {
    u8 pad_00[0x40];
    System *system;
} Mpeg;

extern const char D_004147E0[];
extern const char D_00414820[];
extern const char D_00414860[];

void func_00109790(System *, const char *, s32);
void format_deci2_debug_output(const char *, ...);
s32 func_00106AA8(System *);
s32 func_00108BB8(Mpeg *);
s32 func_00107ED0(Mpeg *, s32, s32);

s32 func_00107348(Mpeg *arg0)
{
    System *system = arg0->system;
    s32 code = 1;
    s32 result = 0;

    system->done = 0;
    if (system->unknown_EC & 0x3F) {
        func_00109790(system, D_004147E0, system->unknown_EC);
        return -1;
    }
    if (system->unknown_878 != 0) {
        format_deci2_debug_output(D_00414820);
        return -1;
    }
    system->unknown_834 = 0;
    do {
        if (result != -1) {
            do {
                code = func_00106AA8(system);
                if (code < 0)
                    return -1;
                if (code == 0 || system->unknown_184 == system->unknown_E8)
                    break;
            } while (system->unknown_858 != 0);
        }
        switch (code) {
        case 0:
            func_00108BB8(arg0);
            system->done = 1;
            break;
        case 1:
            system->unknown_BC = 0;
            system->unknown_B8 = 0;
            system->unknown_B4 = 0;
            result = func_00107ED0(arg0, 0, system->unknown_A8);
            system->unknown_B4++;
            break;
        case 2:
            result = func_00107ED0(arg0, system->unknown_B8, system->unknown_AC);
            system->unknown_B8++;
            break;
        case 3:
        case 4:
            result = func_00107ED0(arg0, system->unknown_BC, system->unknown_B0);
            system->unknown_BC++;
            break;
        }
        if (system->unknown_878 != 0) {
            format_deci2_debug_output(D_00414860);
            return -1;
        }
        if (system->unknown_834 != 0)
            return 1;
    } while (system->done == 0);
    return 1;
}
