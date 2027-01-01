#include "common.h"

void func_001631A0(s32);
s32 strlen_001284F0(const char *);
void func_00163598(u8 *);
s32 func_00163798(s32, s32);
void *memcpy(void *, const void *, u32);

extern s32 D_00419870;
extern s32 D_00419898;
extern s8 D_00436CD0;

void func_001636D0(s8 *arg0)
{
    s32 temp_v0;

    if (arg0 == NULL) {
        func_001631A0((s32)&D_00419870);
        return;
    }
    temp_v0 = strlen_001284F0(arg0);
    if (temp_v0 == 0) {
        D_00436CD0 = 0;
        return;
    }
    func_00163598((u8 *)arg0);
    if (func_00163798((s32)arg0, temp_v0) == 1) {
        memcpy(&D_00436CD0, arg0, temp_v0 + 1);
        return;
    }
    func_001631A0((s32)&D_00419898);
}
