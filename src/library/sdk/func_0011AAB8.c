#include "common.h"

extern char D_00431200[];
extern s32 D_003A6350;

s32 iSignalSema(s32);
u32 strlen_001284F0(const char *);
void *memcpy(void *, const void *, u32);

void func_0011AAB8(char *arg0)
{
    if (arg0 != NULL) {
        s32 size = strlen_001284F0((const char *)((u32)D_00431200 | 0x20000000)) < 0x400
                       ? strlen_001284F0((const char *)((u32)D_00431200 | 0x20000000))
                       : 0x3FF;
        memcpy(arg0, (const char *)((u32)D_00431200 | 0x20000000), size);
        arg0[size] = 0;
    }
    iSignalSema(D_003A6350);
}
