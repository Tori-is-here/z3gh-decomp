#include "m2c_prelude.h"

extern void *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void func_002E8870();
extern const char D_00426C70[];
extern void *D_00428514;
void func_002E8830(void)
{
    D_00428514 = register_tcb(func_002E8870, 0, 0x5000, 0x4000, 2, D_00426C70);
}
