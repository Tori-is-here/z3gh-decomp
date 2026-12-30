#include "m2c_prelude.h"
typedef void (*TaskCallback)(u8 *);
extern u8 *D_00428480;
extern void func_002A82D0(u8 *);
void func_002A8400(void *task)
{
    if (*(s32 *)(D_00428480 + 0x64) == 1) {
        *(TaskCallback *)((u8 *)task + 0x1C) =
            func_002A82D0 == 0 ? (TaskCallback)0 : func_002A82D0;
    }
}
