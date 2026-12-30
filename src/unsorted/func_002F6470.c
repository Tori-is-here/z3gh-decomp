#include "m2c_prelude.h"

extern void func_002F60E0(void *state);
void func_002F6470(u8 *task)
{
    func_002F60E0(*(void **)(task + 0x30));
}
