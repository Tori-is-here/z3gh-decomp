#include "common.h"

extern const u8 D_0041C978;
extern const char D_0041C928[];
extern const char *volatile D_004394E0;

s32 func_0017EC60(s32, s32);
void func_0017CE30(void);
void func_0017E978(void);

s32 func_0017EBE8(s32 arg0, s32 arg1)
{
    s32 result;
    D_004394E0 = D_0041C928;

    if (D_0041C978 != 4)
        for (;;)
            ((void (*)(void)) - 1)();
    result = func_0017EC60(arg0, arg1);
    if (result != 0)
        return result;
    func_0017CE30();
    func_0017E978();
    return 0;
}
