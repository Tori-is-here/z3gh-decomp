#include "m2c_prelude.h"

void func_0023DCD0(void *, s32);
s32 find_character_animation_scale_key_index();
void memset_00125858(void *, s32, s32);
u8 *register_tcb(void *, void *, s32, s32, s32, char *);
void sprintf_00127DD8(char *, void *, s32);
extern char D_00422248[];
extern char D_00422258[];
extern u8 *D_00541CA0[];
extern void func_0023DB50();
extern void func_0023DC30();
extern void func_0023E0B0();

void func_0023E750(s32 arg0, s32 arg1)
{
    char buf[16];
    s32 idx;
    u8 **slot;
    u8 *p;
    u8 *q;
    idx = find_character_animation_scale_key_index();
    slot = &D_00541CA0[idx];
    if (*slot != 0) {
        return;
    }
    sprintf_00127DD8(buf, D_00422248, idx);
    *slot = register_tcb(func_0023E0B0, func_0023DC30, 0x5410, 0x1000, 0x2000000, buf);
    p = *slot + 0x30;
    memset_00125858(p, 0, 0x28);
    *((s32 *)(p + 4)) = idx;
    *((s32 *)(p + 8)) = arg1;
    func_0023DCD0(p, 0);
    sprintf_00127DD8(buf, D_00422258, idx);
    *((u8 **)(p + 0x20)) = register_tcb(func_0023DB50, 0, 0x3A10, 0x1000, 0x2000000, buf);
    q = *((u8 **)(p + 0x20)) + 0x30;
    memset_00125858(q, 0, 4);
    *((u8 **)q) = p;
}
