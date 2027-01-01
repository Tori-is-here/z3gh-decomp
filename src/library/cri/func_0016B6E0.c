#include "common.h"

extern void *volatile D_003CA760;
extern s32 D_003CA778;
extern s32 D_003CA780[];

s32 memcmp(const void *, const void *, u32);
void *memset(void *, s32, u32);
void func_0016B5E0(s32 *);
void func_0016B6D0(void);
void func_0016B618(s32, s32);
void func_0016B600(s32 *);

void func_0016B6E0(void)
{
    s32 lock[4];
    D_003CA760;

    func_0016B5E0(lock);
    if (D_003CA778 == 0) {
        memset(D_003CA780, 0, 0x4700);
        func_0016B6D0();
        func_0016B618(0, 0);
    }
    D_003CA778++;
    func_0016B600(lock);
}
