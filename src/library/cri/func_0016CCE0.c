#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[0x4];
    s32 unknown_18;
} Object;

void func_0016C4E0(const char *);

extern const char D_0041BC98[];
extern const char D_0041BCC0[];

void func_0016CCE0(Object *arg0, s32 arg1)
{
    s32 count;

    if (arg0 == NULL) {
        func_0016C4E0(D_0041BC98);
        return;
    }
    if (arg1 <= 0) {
        func_0016C4E0(D_0041BCC0);
        return;
    }
    count = arg1 / 750;
    if (count > 0x60)
        count = 0x60;
    else if (count <= 0)
        count = 1;
    arg0->unknown_10 = arg1;
    arg0->unknown_18 = count;
}
