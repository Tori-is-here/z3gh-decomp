#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    void *unknown_40;
    u8 pad_44[0x18C];
    s32 unknown_1D0;
    s32 unknown_1D4;
    s32 unknown_1D8;
    s32 unknown_1DC;
    s32 unknown_1E0;
    s32 unknown_1E4;
    s32 unknown_1E8;
    s32 unknown_1EC;
    s32 unknown_1F0;
    s32 unknown_1F4;
    s32 unknown_1F8;
    s32 unknown_1FC;
} Object;

s32 func_0018B740(const char *, ...);

typedef struct Info {
    void *unknown_00;
    void *unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
} Info;

s32 func_0019CAF8(void *, Info *);
void func_00186170(s32);

extern const char D_0041CB48[];

void func_00183158(Object *arg0)
{
    void *handle = arg0->unknown_40;
    s32 current = arg0->unknown_1D0;
    Info info;

    if (current == 0)
        return;
    if (current == arg0->unknown_1F4) {
        info.unknown_00 = (void *)1;
        info.unknown_04 = (void *)current;
        info.unknown_08 = arg0->unknown_1F8;
        info.unknown_0C = arg0->unknown_1FC;
        info.unknown_10 = 0;
        info.unknown_14 = 0;
    } else if (current == arg0->unknown_1D4) {
        info.unknown_00 = 0;
        info.unknown_04 = (void *)current;
        info.unknown_08 = arg0->unknown_1D8;
        info.unknown_0C = arg0->unknown_1DC;
        info.unknown_10 = arg0->unknown_1E0;
        info.unknown_14 = 0;
    } else {
        info.unknown_00 = (void *)arg0->unknown_1E4;
        info.unknown_04 = (void *)current;
        info.unknown_08 = arg0->unknown_1E8;
        info.unknown_0C = arg0->unknown_1EC;
        info.unknown_10 = arg0->unknown_1F0;
        info.unknown_14 = 0;
    }
    if (func_0019CAF8(handle, &info) != 0) {
        func_00186170(-0x138);
        func_0018B740(D_0041CB48);
    }
}
