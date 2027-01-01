#include "common.h"

typedef struct Slot {
    u8 pad_00[0x10];
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
} Slot;

extern Slot D_00430610[][4];
extern s32 D_00430800[];
extern u8 D_004305C0[];

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void (*)(void *), void *);
s32 disable_interrupts(void);
s32 enable_interrupts(void);
void func_0010D3A8(u32, void (*)(void), void *);
void func_00116690(void);

s32 scePadInit2(void)
{
    s32 i;
    s32 enabled;

    for (i = 0; i < 4; i++) {
        D_00430610[0][i].unknown_10 = 0;
        D_00430610[0][i].unknown_18 = 0;
        D_00430610[0][i].unknown_14 = 0;
        D_00430610[1][i].unknown_10 = 0;
        D_00430610[1][i].unknown_18 = 0;
        D_00430610[1][i].unknown_14 = 0;
    }
    D_00430800[0] = 16;
    D_00430800[4] = 0;
    if (sceSifCallRpc(D_004305C0, 1, 0, D_00430800, 128, D_00430800, 128, NULL, NULL) < 0)
        return 0;
    enabled = disable_interrupts();
    func_0010D3A8(0x80000019, func_00116690, NULL);
    if (enabled == 1)
        enable_interrupts();
    return D_00430800[3];
}
