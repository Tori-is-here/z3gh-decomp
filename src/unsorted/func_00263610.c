#include "m2c_prelude.h"

M2C_UNK func_0020CE20();
extern void func_002635C0();

typedef struct {
    u8 pad0[0x14];
    void *cb;
    u8 pad1[0x10];
    s8 val;
} Obj;

s32 func_00263610(Obj *arg0, void *arg1)
{
  long new_var2;
  void *temp_v1;
  temp_v1 = *((void **) (((s8 *) arg1) + 0x2C));
  if ((*((s32 *) (((s8 *) temp_v1) + 0))) != 0)
  {
    arg0->val = (new_var2 = (s8) (*((s32 *) (((s8 *) temp_v1) + 4))));
    arg0->cb = (void *) func_002635C0;
  }
  else
  {
    if (arg0->cb == (void *) func_002635C0)
    {
      func_0020CE20(arg0->val);
      arg0->cb = (void *) 0;
    }
  }
  return 1;
}
