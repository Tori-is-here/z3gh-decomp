#include "m2c_prelude.h"

typedef struct {
  s32 a0;
  f32 a4;
  void (*a8)(void *);
} Sub;

void *register_tcb(void *fn, s32 a, s32 b, s32 c, s32 d, void *e);
void retire_tcb_record(void *);
extern void func_001CC150();
extern void func_001CC160();
extern s32 D_004208C0[];
extern s8 *D_00428160;

s32 func_001CD940(void **arg0, void *arg1)
{
    s32 *p = *((s32 **)(((s8 *)arg1) + 0x2C));
    s8 *o = *arg0;
    s32 s2 = p[0];
    s32 s1 = p[1];
    s32 s0 = p[2];
    s8 *t;
    Sub *sub;
    s8 *g;
    u8 *data;
    t = register_tcb(func_001CC160, 0, *((s32 *)(o + 0x10)), *((s32 *)(o + 0x14)), *((s32 *)(o + 0x18)),
                     D_004208C0);
    data = ((u8 *)t) + 0x30;
    *((s32 *)(data + 0x0)) = 0;
    *((f32 *)(data + 0x4)) = s2;
    *((void **)(data + 0x8)) = func_001CC150;
    *((s32 *)(data + 0xc)) = ((s32 *)(D_00428160 + 0x8974))[s0];
    *((s32 *)(data + 0x10)) = s1;
    g = D_00428160;
    sub = (Sub *)(t + 0x30);
    if (*((s32 *)(g + 0x892C)) == 0) {
        sub->a0++;
        if (!(sub->a0 * *((f32 *)(g + 0x8930)) < sub->a4)) {
            sub->a8(t);
            retire_tcb_record(t);
        }
    }
    return 1;
}
