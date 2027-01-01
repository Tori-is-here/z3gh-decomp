#include "common.h"

typedef struct Object {
    u8 unknown_00[2];
    s16 unknown_02;
    s32 unknown_04;
    u8 *unknown_08;
    s8 unknown_0C;
    s8 unknown_0D;
    s8 unknown_0E;
    s8 unknown_0F;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s16 unknown_1C;
    u8 unknown_1E[2];
    s32 unknown_20;
    s16 unknown_24;
    s16 unknown_26;
    s32 unknown_28;
    s32 unknown_2C;
    s32 unknown_30;
    s32 unknown_34;
    s32 unknown_38;
    s32 unknown_3C;
    s32 unknown_40;
    s32 unknown_44;
    u8 unknown_48[8];
    s32 unknown_50;
    s32 unknown_54;
    s32 unknown_58;
    s32 unknown_5C;
    s32 unknown_60;
    s32 unknown_64;
    u8 unknown_68[0x20];
    s32 unknown_88;
    s32 unknown_8C;
    u8 unknown_90[8];
    s16 unknown_98;
    u8 unknown_9A[0x1A];
    void *unknown_B4;
    u8 unknown_B8[0x14];
    s32 unknown_CC;
    s32 unknown_D0[4];
    s16 unknown_E0;
    s16 unknown_E2;
} Object;

typedef struct Keys {
    s16 unknown_00;
    s16 first;
    s16 second;
    s16 third;
} Keys;

extern void (*D_003B7890)(void *, Keys *);
extern const char D_00417A58[];
extern const char D_00417A78[];

s32 func_00152438(Object *, u8, u8, s32, s16 *, s16 *, s16 *);
s32 func_00153C40(const u8 *, s32, s16 *, s8 *, s8 *, s8 *, s8 *, s32 *, s32 *, s32 *);
s32 func_00153D40(const u8 *, s32, s16 *);
s32 func_00153DC0(const u8 *, s32, u8 *, u8 *);
s32 func_00153E38(const u8 *, s32, s16 *, s16 *);
s32 func_00153F70(const u8 *, s32, s32 *, s16 *, s16 *, s32 *, s32 *, s32 *, s32 *);
s32 func_001541D0(const u8 *, s32, s32 *, s32 *, s16 *, s16 *);
void func_001555F8(const char *, const char *);
void func_00162E20(u8 *, s32, s16);
void func_00162E48(u8 *, s16 *, s16 *);
void func_00162E98(u8 *, s16, s16, s16);

s32 func_00151CB0(Object *arg0, const u8 *arg1, s32 arg2)
{
    s16 left[8];
    s16 right[8];
    Keys keys;
    s16 size;
    u8 kind;
    u8 version;
    s16 first;
    s16 second;
    s16 third;

    arg0->unknown_02 = 1;
    if (func_00153C40(arg1, arg2, &size, &arg0->unknown_0C, &arg0->unknown_0D, &arg0->unknown_0F,
                      &arg0->unknown_0E, &arg0->unknown_14, &arg0->unknown_18, &arg0->unknown_10) < 0)
        return 0;
    if (arg0->unknown_0C >= 5) {
        if (arg0->unknown_B4 == 0) {
            func_001555F8(D_00417A58, D_00417A78);
            return -1;
        }
        arg0->unknown_0D = 8;
        arg0->unknown_0F = arg0->unknown_0E * 192;
        arg0->unknown_10 = 96;
        arg0->unknown_98 = 10;
        arg0->unknown_1C = 0;
        arg0->unknown_24 = 0;
        arg0->unknown_26 = 0;
        arg0->unknown_20 = 0;
        arg0->unknown_28 = 0;
        arg0->unknown_2C = 0;
        arg0->unknown_30 = 0;
        arg0->unknown_34 = 0;
        arg0->unknown_88 = 0;
        if (func_00153DC0(arg1, arg2, &kind, &version) < 0)
            return 0;
        keys.unknown_00 = 0;
        if (func_00152438(arg0, kind, version, arg0->unknown_18, &keys.first, &keys.second, &keys.third) < 0)
            return -1;
        if (D_003B7890 != 0)
            D_003B7890(arg0->unknown_B4, &keys);
    } else {
        if (func_00153DC0(arg1, arg2, &kind, &version) < 0)
            return 0;
        if (func_00152438(arg0, kind, version, arg0->unknown_18, &first, &second, &third) < 0)
            return -1;
        func_00162E98(arg0->unknown_08, first, second, third);
        if (func_00153D40(arg1, arg2, &arg0->unknown_1C) < 0)
            return 0;
        if (func_00153E38(arg1, arg2, left, right) < 0)
            return 0;
        func_00162E20(arg0->unknown_08, arg0->unknown_14, arg0->unknown_1C);
        func_00162E48(arg0->unknown_08, left, right);
        func_00153F70(arg1, arg2, &arg0->unknown_20, &arg0->unknown_24, &arg0->unknown_26, &arg0->unknown_28,
                      &arg0->unknown_2C, &arg0->unknown_30, &arg0->unknown_34);
        func_001541D0(arg1, arg2, &arg0->unknown_CC, arg0->unknown_D0, &arg0->unknown_E0, &arg0->unknown_E2);
        arg0->unknown_98 = 0;
    }
    arg0->unknown_50 = arg0->unknown_0E;
    arg0->unknown_54 = arg0->unknown_0F;
    arg0->unknown_58 = arg0->unknown_10;
    arg0->unknown_5C = arg0->unknown_3C;
    arg0->unknown_60 = arg0->unknown_40;
    arg0->unknown_64 = arg0->unknown_44;
    arg0->unknown_8C = 0;
    return size;
}
