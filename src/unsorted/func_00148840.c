#include "m2c_prelude.h"
extern void func_001484A0(void);
s32 func_00148840(void)
{
    func_001484A0();
    asm {
        sync.l
        ei
    }
    return 0;
}
