#include "common.h"

extern s32 D_003A4794;
extern s32 D_003A47E0;
extern s32 D_003A47A0;
extern s32 D_003A47A8;
extern s32 D_003A47AC;
extern s32 D_003A47B0;

s32 SignalSema(s32);
s32 DeleteSema(s32);
s32 disable_interrupts(void);
s32 enable_interrupts(void);
void func_0010D420(u32);

void func_00118460(void)
{
    s32 enabled;

    if (D_003A4794 != 0) {
        do {
            D_003A47E0 = -1;
        } while (0);
        SignalSema(D_003A47A0);
    }
    DeleteSema(D_003A47A8);
    DeleteSema(D_003A47AC);
    DeleteSema(D_003A47B0);
    DeleteSema(D_003A47A0);
    enabled = disable_interrupts();
    func_0010D420(0x80000012);
    if (enabled)
        enable_interrupts();
}
