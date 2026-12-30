#include "m2c_prelude.h"

extern void func_00313190(void *state);
void func_00313B40(u8 *task)
{
    func_00313190(*(void **)(task + 0x30));
}
