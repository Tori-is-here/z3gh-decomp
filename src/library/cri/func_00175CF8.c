#include "common.h"

void func_00175D58(void *, void *, s32);
s32 *func_00175E50(void);

void func_00175CF8(void *arg0, void *arg1, s32 arg2)
{
    if (arg2 == 0) {
        func_00175D58(arg0, arg1, func_00175E50());
        return;
    }
    func_00175D58(arg0, arg1, arg2);
}
