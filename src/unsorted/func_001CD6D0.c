#include "m2c_prelude.h"

typedef struct {
  s32 count;
  f32 limit;
  void (*cb)(void *);
} Sub;

u8 *register_tcb(void *, s32, s32, s32, s32, void *);
void retire_tcb_record(void *);
extern void func_001CC130();
extern void func_001CC160();
extern u8 D_004208C0[];
extern u8 *g_render_data_base;

s32 func_001CD6D0(u8 **arg0, u8 *arg1)
{
    s32 *p = *((s32 **)(arg1 + 0x2C));
    u8 *q = *arg0;
    s32 c;
    s32 b;
    s32 a;
    u8 *t;
    Sub *s;
    u8 *g;
    a = p[0];
    b = p[1];
    c = p[2];
    t = register_tcb(func_001CC160, 0, *((s32 *)(q + 0x10)), *((s32 *)(q + 0x14)), *((s32 *)(q + 0x18)),
                     D_004208C0);
    *((s32 *)(t + 0x30)) = 0;
    *((f32 *)(t + 0x34)) = a;
    *((void **)(t + 0x38)) = func_001CC130;
    *((s32 *)(t + 0x3C)) = c;
    *((s32 *)(t + 0x40)) = b;
    s = (Sub *)(t + 0x30);
    g = g_render_data_base;
    if (*((s32 *)(g + 0x892C)) == 0) {
        s->count++;
        if (!(s->count * *((f32 *)(g + 0x8930)) < s->limit)) {
            s->cb(t);
            retire_tcb_record(t);
        }
    }
    return 1;
}
