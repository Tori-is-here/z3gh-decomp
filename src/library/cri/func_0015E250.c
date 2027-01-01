#include "common.h"

void func_001713C0(void);
void func_001713D8(void);

void func_0015E250(void *arg0)
{
    func_001713C0();
    if (((*(s32 *)((u8 *)arg0 + 0)) & 0xFFFF00) == 0x10200) {
        (*(s8 *)((u8 *)arg0 + 0x48)) = 1;
        if ((*(s8 *)((u8 *)arg0 + 0x47)) == 1) {
            (*(s8 *)((u8 *)arg0 + 0x47)) = 0;
        }
    } else {
        (*(s8 *)((u8 *)arg0 + 1)) = 1;
    }
    func_001713D8();
}
