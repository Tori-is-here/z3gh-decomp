#include "common.h"

void func_00153988(void);
void func_001539A0(void);

void func_0015EA38(void *arg0, void **arg1)
{
    s32 temp_v0;

    (*(void ***)((u8 *)arg0 + 4)) = arg1;
    func_00153988();
    (*(s32 *)((u8 *)arg0 + 0x40)) = (((*(s32(**)(void **, s32))((u8 *)*arg1 + 0x24))(arg1, 0)) +
                                     (*(s32(**)(void **, s32))((u8 *)*arg1 + 0x24))(arg1, 1));
    func_001539A0();
    temp_v0 = (*(s32 *)((u8 *)arg0 + 0x40));
    (*(s32 *)((u8 *)arg0 + 0x18)) = temp_v0;
    (*(s32 *)((u8 *)arg0 + 0x1C)) = temp_v0;
}
