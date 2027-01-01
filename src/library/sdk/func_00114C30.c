#include "common.h"

typedef struct Node {
    struct Node *next;
    u8 pad_04[0x3C];
} Node;

typedef struct State {
    s64 unknown_00;
    s32 handler;
    s32 unknown_0C;
    s32 unknown_10;
    Node *volatile free;
} State;

#define T0_MODE (*(volatile u32 *)0x10001010)

s32 disable_interrupts(void);
s32 enable_interrupts(void);
s32 func_00109F50(s32, s32 (*)(s32), s32, s32);
void func_0010ADA8(s32);
void func_00114C00(s32);
void func_00114C10(s32);
void func_00114C20(s32);
void func_00115F00(void);
void *memset(void *, s32, u32);
s32 func_001151D0(s32);

extern State D_003A46C8;
extern Node D_0042DF80[128];

s32 func_00114C30(s32 arg0)
{
    s32 i;
    s32 enabled;
    s32 handler;
    u32 mode;

    if (D_003A46C8.handler >= 0) {
        return 0x80008001;
    }
    D_003A46C8.unknown_00 = 0;
    D_003A46C8.unknown_10 = 0;
    memset(D_0042DF80, 0, sizeof(D_0042DF80));
    D_003A46C8.free = D_0042DF80;
    for (i = 0; i < 128; i++) {
        D_0042DF80[i].next = &D_0042DF80[i + 1];
    }
    D_0042DF80[127].next = 0;
    func_00115F00();
    handler = func_00109F50(11, func_001151D0, 0, 0);
    if (handler < 0) {
        return 0x80009021;
    }
    D_003A46C8.handler = handler;
    enabled = disable_interrupts();
    mode = T0_MODE;
    mode = (mode & ~3) | arg0;
    mode |= 0x300;
    if (!(mode & 0x80)) {
        func_00114C00(0);
        mode |= 0xC80;
        func_00114C20(0xFFFF);
    }
    func_00114C10(mode);
    func_0010ADA8(11);
    if (enabled != 0) {
        enable_interrupts();
    }
    return 0;
}
