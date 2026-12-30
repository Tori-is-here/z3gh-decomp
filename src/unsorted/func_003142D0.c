#include "m2c_prelude.h"

s32 allocate_pool_block(s32, s32, void *, s32);
void memset_00125858(s32, s32, s32);
void *register_tcb(void *, s32, s32, s32, s32, void *);
void set_global_flag_001F35C0(void);
extern char D_00427550[];
extern char D_00427570[];
extern void *D_00428568;
extern void func_00313E80();

void func_003142D0(void)
{
  void *p;
  s32 *q;
  s32 v;
  p = D_00428568;
  {
    u8 *t = register_tcb(&func_00313E80, 0, 0x2000, 8, 2, D_00427550);
    *(void **)((u8 *)p + 0xC) = t;
    q = (s32 *)(t + 0x30);
    q[1] = 0xA;
  }
  v = allocate_pool_block(0x8c, 0, D_00427570, 0x9F);
  *q = v;
  memset_00125858(v, 0, 0x8c);
  set_global_flag_001F35C0();
}
