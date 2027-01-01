#include "common.h"

typedef struct Object {
    u8 pad_00[0x31E8];
    void *unknown_31E8;
} Object;

s32 func_00191F78(Object *);
s32 func_00191D58(void *, u32);
void func_0019D678(void *, s32 *);
s32 func_0019D888(void *, s32, s32 *, s32 *);

s32 func_0019D7E0(Object *arg0, s32 arg1, s32 *arg2, s32 *arg3)
{
    s32 info[4];
    u16 temp1 = 0;

    *arg2 = temp1;
    *arg3 = 1;
    temp1 = func_00191F78(arg0) != 0;
    if (temp1)
        return func_00191D58(0, 0xFF000157);
    else {
        void **temp2 = &arg0->unknown_31E8;
        temp1 = 0;
        func_0019D678(*temp2, info);
        if (!(info[temp1] != temp1)) {
            return temp1;
        }
        func_0019D888(*temp2, arg1, arg2, arg3);
        return temp1;
    }
}
