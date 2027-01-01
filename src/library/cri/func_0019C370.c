#include "common.h"

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
s32 func_0019C548(void *);
s32 func_00191070(u8 *);
s32 func_0018EB80(void *);
s32 func_0019C410(void *);

extern s32 D_003DEAE4;

s32 func_0019C370(u8 *arg0)
{
    s32 i;
    s32 temp_a1;

    if (func_00191F78(arg0) != 0) {
        return func_00191D58(0, -0xFFFECF);
    }
    func_0019C548(arg0);
    func_00191070(arg0 + 0x78);
    func_0018EB80(arg0);
    temp_a1 = func_0019C410(arg0);
    for (i = 0; i < 8; i++) {
        if (*(s32 *)((u8 *)(&D_003DEAE4) + i * 4) == arg0) {
            *(s32 *)((u8 *)(&D_003DEAE4) + i * 4) = 0;
        }
    }
    return temp_a1;
}
