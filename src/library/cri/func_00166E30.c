#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    s8 pad_03;
    void *unknown_04;
    u8 pad_08[0x3C];
} Object;
void func_00167540(void);
void *memset(void *, s32, u32);
s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);
extern s32 D_003C8EC0;
extern void *D_00436E40;
extern s32 D_00436F40;
void func_00166E30(void *arg0)
{
    D_00436E40 = arg0;
    sceSifCallRpc(&D_003C8EC0, 3, 0, &D_00436E40, 4, &D_00436F40, 0, NULL, NULL);
}
void func_001670E8(Object *arg0)
{
    arg0->unknown_02 = 0;
    if (arg0->unknown_01 == 1) {
        do {
            func_00167540();
        } while (arg0->unknown_01 == 1);
    }
    func_00166E30(arg0->unknown_04);
    memset(arg0, 0, sizeof(Object));
}
