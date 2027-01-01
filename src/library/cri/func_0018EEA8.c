#include "common.h"

typedef struct Object Object;

s32 func_0018EF50(s32);
s32 func_00191D58(void *, u32);
s32 func_001A0890(Object *, s32);
s32 func_0018EF98(Object *, s32, s32);

s32 func_0018EEA8(Object *arg0, s32 arg1)
{
    s32 mode;

    if (func_0018EF50(arg1) != 0)
        return func_00191D58(arg0, 0xFF000408);
    if (func_001A0890(arg0, 1) != 0)
        mode = 0;
    else if (func_001A0890(arg0, 2) != 0)
        mode = 1;
    else if (func_001A0890(arg0, 3) != 0)
        mode = 2;
    else
        mode = 0;
    return func_0018EF98(arg0, arg1, mode);
}
