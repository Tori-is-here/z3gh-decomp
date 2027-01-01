#include "common.h"

typedef void (*Converter)(s32, s32 *, s32 *, s32 *);

extern s32 D_0041EE10[];
extern Converter D_0041EE38[][2];

s32 func_00191D58(void *, u32);

void func_0019F518(s32 *arg0, s32 *arg1, s32 *arg2)
{
    s32 rate = D_0041EE10[arg0[0]];
    Converter converter = D_0041EE38[arg0[0]][arg0[1]];

    if (converter == NULL) {
        func_00191D58(NULL, 0xFF000221);
        *arg1 = 0;
        *arg2 = 1;
        return;
    }
    converter(rate, arg0, arg1, arg2);
}
