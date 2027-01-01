#include "common.h"

s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);
s32 func_0010B2D8(s32);

s32 func_0010EA50(void *arg0, s32 arg1, s32 arg2, void *arg3, s32 arg4, void *arg5, s32 arg6, void *arg7,
                  void *arg8, s32 arg9)
{
    s32 i = 0;
    s32 delay = 1;
    s32 result;

    do {
        result = sceSifCallRpc(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8) < 0;
        if (result == 0 || arg9 != 0)
            break;
        func_0010B2D8(delay * 1000);
        if (delay < 127)
            delay *= 2;
        i++;
    } while (i < 101);
    return result;
}
