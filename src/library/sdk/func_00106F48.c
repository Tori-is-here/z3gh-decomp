#include "common.h"

typedef struct Callback {
    void *function;
    void *gp;
    void *argument;
} Callback;

typedef struct Frame {
    u8 data[104];
} Frame;

typedef struct FrameSet {
    Frame *first;
    Frame *second;
    Frame *third;
} FrameSet;

typedef struct Mpeg Mpeg;
typedef struct System {
    u8 pad_000[0xC];
    Callback callbacks[7];
    s32 buffer;
    s32 unknown_064;
    u8 pad_068[0x24];
    s32 unknown_08C;
    s64 unknown_090;
    s32 unknown_098;
    s32 unknown_09C;
    s64 unknown_0A0;
    s32 unknown_0A8;
    s32 unknown_0AC;
    s32 unknown_0B0;
    u8 pad_0B4[0xC];
    s32 unknown_0C0;
    s32 unknown_0C4;
    s32 unknown_0C8[14];
    s64 unknown_100;
    s32 unknown_108;
    s32 unknown_10C;
    s32 unknown_110;
    s32 unknown_114;
    s32 heap[44];
    Frame *unknown_1C8[2];
    s32 unknown_1D0;
    Frame *unknown_1D4[3];
    s32 unknown_1E0;
    Frame *unknown_1E4[3];
    s32 unknown_1F0;
    Frame *unknown_1F4;
    Frame frames[9];
    u8 pad_5A0[0x2BC];
    s32 unknown_85C;
    s32 unknown_860;
    s32 unknown_864;
    Mpeg *mpeg;
    u8 pad_86C[0x1134];
} System;

struct Mpeg {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    u8 pad_0C[4];
    s64 unknown_10;
    s64 unknown_18;
    s64 unknown_20;
    s64 unknown_28;
    s64 unknown_30;
    s64 unknown_38;
    System *system;
};

void *memset(void *, s32, u32);
void func_00109738(System *, const char *);
void func_00109790(System *, const char *, ...);
void func_00108138(void *, void *, s32);
s32 func_00108170(System *, void *, s32, s32);
void func_00106E78(System *);
void func_00107C88(Mpeg *);
s32 func_00107F18(Mpeg *);
void func_00108150(void *);
void func_001081F8(void);
void func_00108220(void);

extern const char D_004147B8[];
extern const char D_00414768[];
extern const char D_00414790[];

s32 func_00106F48(Mpeg *arg0, u8 *arg1, s32 arg2)
{
    System *system;
    s32 left;
    u32 offset;

    memset(arg1, 0, arg2);
    system = (System *)(((u32)arg1 + 3) / 4 * 4);
    left = arg2 - ((u8 *)system - arg1);
    if (left < (s32)sizeof(System)) {
        func_00109738(system, D_004147B8);
        return 0;
    }
    arg0->system = system;
    left -= sizeof(System);
    func_00108138(system->heap, (u8 *)system + sizeof(System), left);
    arg0->unknown_00 = 0;
    arg0->unknown_04 = 0;
    arg0->unknown_08 = 0;
    arg0->unknown_10 = -1;
    arg0->unknown_18 = -1;
    arg0->unknown_20 = 0;
    arg0->unknown_28 = -1;
    arg0->unknown_30 = -1;
    arg0->unknown_38 = 0;
    system->unknown_0C8[0] = 0;
    system->unknown_0C8[1] = 0;
    system->unknown_0C8[2] = 0;
    system->unknown_0C8[3] = 0;
    system->unknown_0C8[4] = 0;
    system->unknown_0C8[5] = 0;
    system->unknown_0C8[6] = 0;
    system->unknown_0C8[7] = 0;
    system->unknown_0C8[8] = 0;
    system->unknown_0C8[9] = 0;
    system->unknown_0C8[10] = 0;
    system->unknown_0C8[11] = 0;
    system->unknown_0C8[12] = 0;
    system->unknown_0C8[13] = 0;
    system->unknown_108 = 0;
    system->callbacks[0].function = 0;
    system->callbacks[1].function = 0;
    system->callbacks[4].function = 0;
    system->callbacks[5].function = 0;
    system->callbacks[6].function = 0;
    system->unknown_100 = -1;
    system->callbacks[2].function = func_001081F8;
    system->callbacks[3].function = func_00108220;
    system->buffer = func_00108170(system, system->heap, 2048, 8);
    system->unknown_064 = 0;
    system->unknown_10C = 0;
    system->unknown_110 = 0;
    system->unknown_114 = 0;
    system->unknown_08C = 0;
    system->unknown_090 = 0;
    system->unknown_098 = -1;
    system->unknown_0A0 = 0;
    system->unknown_09C = 0;
    system->unknown_0C0 = 0;
    system->unknown_0C4 = 1;
    system->unknown_0A8 = -1;
    system->unknown_0AC = -1;
    system->unknown_0B0 = -1;
    system->mpeg = arg0;
    func_00106E78(system);
    func_00107C88(arg0);
    func_00107F18(arg0);
    system->unknown_1C8[0] = &system->frames[0];
    system->unknown_1C8[1] = &system->frames[1];
    system->unknown_1D4[0] = &system->frames[2];
    system->unknown_1D4[1] = &system->frames[3];
    system->unknown_1D4[2] = &system->frames[4];
    system->unknown_1E4[0] = &system->frames[5];
    system->unknown_1E4[1] = &system->frames[6];
    system->unknown_1E4[2] = &system->frames[7];
    system->unknown_1F4 = &system->frames[8];
    func_00108150(system->heap);
    system->unknown_860 = -1;
    system->unknown_85C = 0;
    system->unknown_864 = 0;
    offset = (u32)&system->unknown_0C0 & 0x3F;
    if (offset != 0) {
        func_00109790(system, D_00414768, offset);
        return 0;
    }
    offset = (u32)&system->unknown_100 & 0x3F;
    if (offset != 0) {
        func_00109790(system, D_00414790, offset);
        return 0;
    }
    return 1;
}
