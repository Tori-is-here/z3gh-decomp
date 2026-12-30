#include "m2c_prelude.h"

extern void func_00268E50(s32);
extern s32 func_002DC9E0(void);
extern s32 D_00428380;
extern void func_001F35A0(s8);
void func_00268F90(u8 *task)
{
    func_00268E50(*(s32 *)(task + 0x34));
    if (func_002DC9E0() == 0)
        return;
    if (D_00428380 != 0)
        func_001F35A0(5);
}
