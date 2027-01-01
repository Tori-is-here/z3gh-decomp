#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 unknown_10;
} Object;

void func_001A0710(s32, s32, s32);
void func_001A0650(s32, s32, s32);

void func_001A04F0(s32 arg0, Object *arg1)
{
    func_001A0710(arg0, 1, 2);
    func_001A0650(arg0, 2, 3);
    if (arg1->unknown_10 != 0) {
        func_001A0710(arg0, 3, 4);
        func_001A0650(arg0, 4, 5);
        func_001A0710(arg0, 5, 6);
        return;
    }
    func_001A0710(arg0, 3, 6);
}
