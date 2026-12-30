#include "m2c_prelude.h"

extern u8 *D_004283AC;
extern void func_0027BF80(void);
void func_0027E160(void)
{
    *(s32 *)(D_004283AC + 0xA0) += 1;
    *(s32 *)(D_004283AC + 0x100) += 1;
    *(s32 *)(D_004283AC + 0x130) += 1;
    *(s32 *)(D_004283AC + 0x190) += 1;
    *(s32 *)(D_004283AC + 0xD0) += 1;
    func_0027BF80();
}
