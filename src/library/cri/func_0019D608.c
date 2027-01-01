#include "common.h"

typedef struct Object {
    u8 pad_00[0x31E8];
    s32 unknown_31E8;
} Object;

s32 func_00191D58(s32, s32);
s32 func_00191F78();
void func_0019D678(s32, s32 *);

s32 func_0019D608(Object *arg0, s32 *arg1)
{
    *arg1 = 0;
    if (func_00191F78() != 0) {
        return func_00191D58(0, 0xFF000155);
    }
    func_0019D678(arg0->unknown_31E8, arg1);
    return 0;
}
