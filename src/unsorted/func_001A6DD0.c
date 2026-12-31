#include "m2c_prelude.h"

typedef struct Table {
    u8 unknown_00[0x10];
} Table;

extern void func_001A6690(void);
extern void func_001A6700(void);
extern void func_001A6710(void);
extern void func_001A6780(void);
extern void func_001A67F0(void);
extern void func_001A6860(void);
extern void func_001A68D0(void);
extern void func_001A68F0(void);
extern void func_001A6910(void);
extern void func_001A6930(void);
extern Table D_003DF340[];
extern Table D_003DF380[];
extern Table D_003DF3A0[];
extern Table D_003DF3E0[];
extern Table D_003DF410[];
extern s32 D_00427EE8;
extern s32 D_00427F20;
typedef void (*Setup)(void);
extern Setup D_00434724[];
extern void func_001A6950(void);

s32 func_001A6DD0(Table **output, s32 unused, s32 flags)
{
    s32 index = -1;
    Setup setup;
    u32 kind;
    D_00434724[0] = 0;
    D_00427F20 = 0;
    *output = 0;
    switch ((flags & 0x03C00000) >> 22) {
    case 1:
        if ((flags & 7) == 5 && D_00427EE8 == 1)
            index = 0;
        if ((flags & 7) == 1 && D_00427EE8 == 1)
            index = 1;
        D_00427F20 = 1;
        if (index != -1) {
            *output = &D_003DF380[index];
            D_00434724[0] = func_001A6700;
            return index + 0x40000000;
        }
        return -1;

    case 2:
        kind = flags & 7;
        if (kind == 0)
            index = 0;
        if (kind == 1)
            index = 1;
        if (kind == 5)
            index = 2;
        if (kind == 4)
            index = 3;
        D_00427F20 = 1;
        if (index != -1) {
            *output = &D_003DF3A0[index];
            D_00434724[0] = 0;
            return index + 0x40000020;
        }
        return -1;

    case 3:
        if (!(flags & 0x80000000)) {
            if ((flags & 7) == 5)
                index = 0;
            if ((flags & 7) == 4)
                index = 1;
            if ((flags & 7) == 6)
                index = 2;
        }
        D_00427F20 = 1;
        if (index != -1) {
            *output = &D_003DF3E0[index];
            D_00434724[0] = func_001A6690;
            return index + 0x40000030;
        }
        return -1;

    case 5:
        if ((flags & 0x2008) == 0x2008) {
            if ((flags & 7) == 5)
                index = 0;
            if (index != -1) {
                *output = &D_003DF410[index];
                D_00434724[0] = func_001A6950;
                return index + 0x40000040;
            }
            return -1;
        }
        break;

    case 6:
        setup = func_001A6930;
        goto pair;

    case 7:
        setup = func_001A6910;
        goto pair;

    case 8:
        setup = func_001A68F0;
        goto pair;

    case 9:
        setup = func_001A68D0;
    pair:
        kind = flags & 7;

        if (kind == 5 && (flags & 0x20) && D_00427EE8 == 1) {
            index = (flags & 0x80) ? 3 : 1;
        } else if (kind == 6 && (flags & 0x20)) {
            index = (flags & 0x80) ? 2 : 0;
        }
        if (index != -1) {
            *output = &D_003DF340[index];
            D_00434724[0] = setup;
            return index + 0x40000010;
        }
        break;

    case 10:
        setup = func_001A6860;
        goto triple;

    case 11:
        setup = func_001A67F0;
        goto triple;

    case 12:
        setup = func_001A6780;
        goto triple;

    case 13:
        setup = func_001A6710;
    triple:
        kind = flags & 7;

        if (kind == 5 && (flags & 0x20) && D_00427EE8 == 1) {
            index = (flags & 0x80) ? 3 : 1;
        } else if (kind == 6 && (flags & 0x20)) {
            index = (flags & 0x80) ? 2 : 0;
        }
        D_00434724[0] = setup;
        if (index != -1) {
            *output = &D_003DF340[index];
            return index + 0x40000010;
        }
        break;
    }

    *output = 0;
    return 0;
}
