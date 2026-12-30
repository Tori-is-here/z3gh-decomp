#include "m2c_prelude.h"
#include "chooser_tcb.h"

s32 allocate_pool_block(s32, s32, void *, s32);
void memset_00125858(s32, s32, s32);
tcb_record *register_tcb(ChooserFrame, ChooserFrame, u32, u32, u32, const char *);
void set_global_flag_001F35C0(void);
extern const char D_00427640[];
extern char D_00427660[];
extern void *D_00428570;
extern void func_003166C0(tcb_record *);

void func_00316C60(void)
{
  void *p;
  s32 *q;
  s32 v;
  p = D_00428570;
  {
    u8 *t = (u8 *)register_tcb(&func_003166C0, 0, 0x2000, 8, 2, D_00427640);
    *(void **)((u8 *)p + 0xC) = t;
    q = (s32 *)(t + 0x30);
    q[1] = 0xA;
  }
  v = allocate_pool_block(0x28, 0, D_00427660, 0x95);
  *q = v;
  memset_00125858(v, 0, 0x28);
  set_global_flag_001F35C0();
}
