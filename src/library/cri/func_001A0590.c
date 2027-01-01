#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
} Object;

void func_001A0710(s32, s32, s32);
void func_001A0650(s32, s32, s32);

void func_001A0590(s32 arg0, Object *arg1)
{
    func_001A0710(arg0, 2, 3);
    func_001A0650(arg0, 3, 4);
    if (arg1->unknown_14 != 0) {
        func_001A0710(arg0, 4, 5);
        func_001A0650(arg0, 5, 6);
        func_001A0710(arg0, 6, 7);
        return;
    }
    func_001A0710(arg0, 4, 7);
}
