#include "m2c_prelude.h"

void set_global_flag_001F35C0(void);
extern void func_0031C6D0(void);
extern u8 D_00427770[];
extern s16 D_00427750[];
extern u8 D_0049612D[];
extern u8 D_0046A5B0[];
extern u8 D_00495599[];
extern u8 D_00578C86[];
void *register_tcb(void (*)(void), s32, s32, s32, s32, void *);
void func_00289280(s32, s32, s32, s32);
void func_00271B40(void *, s32);
void func_002ED860(unsigned long, s32);
void begin_fade_decrement(s32, s32);

typedef struct {
    s8 pad_0[0x30];
    s16 unk_30;
    s8 pad_32[0x2];
    s16 unk_34;
} S_tcb;

void func_0031C850(s64 arg0)
{
    s32 index;
    s32 limit;
    u8 *count;
    S_tcb *tcb;
    u8 *data;
    set_global_flag_001F35C0();
    tcb = register_tcb(func_0031C6D0, 0, 0x2000, 8, 2, D_00427770);
    data = ((u8 *)tcb) + 0x30;
    tcb->unk_30 = arg0;
    *((s16 *)(data + 0x2)) = 0;
    tcb->unk_34 = 0;
    if (((s16)arg0) >= 0) {
        index = D_00427750[(s16)arg0];
        limit = D_0049612D[index * 0x28];
        func_00289280(0x3000, index, 1, 0x11403000);
        func_00271B40(D_0046A5B0, index);
        count = &D_00495599[index];
        *((s16 *)(data + 4)) = *count == 0;
        if (*count < limit) {
            *count = *count + 1;
        }
        D_00578C86[index] = *count;
    }
    func_002ED860(0x3000, 0);
    begin_fade_decrement(-1, 0);
}
