#include "m2c_prelude.h"
typedef struct { char pad0[0x14]; s32 a; char pad18[4]; s32 b; char pad20[10]; s16 c, d; char pad2e[8]; s16 e; s32 f; } State;
extern State D_00542820[], D_00542CA0[];
extern char D_004223C0[], D_004223C8[];
extern void func_002498B0(void), func_002497C0(void);
extern void register_tcb(void (*)(void), void *, int, int, int, void *);
extern void func_0024D300(void), func_00257640(void), func_00260890(void), func_002D2820(void);
static inline void init(State *p) {
 p->a = -1; p->b = -1; p->f = -1; p->c = 0; p->d = 0; p->e = 0;
}
void func_0024BB60(void)
{
  State (*new_var2)[];
  State (*new_var3)[];
  init(*(new_var2 = &D_00542820));
  init(*(new_var3 = &D_00542CA0));
  register_tcb(func_002498B0, 0, 0x5900, 0x400, 0x800002, D_004223C0);
  register_tcb(func_002497C0, 0, 0x3710, 0x400, 0x800002, D_004223C8);
  func_0024D300();
  func_00257640();
  func_00260890();
  func_002D2820();
}
