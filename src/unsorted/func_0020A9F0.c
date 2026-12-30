#include "m2c_prelude.h"

extern s32 D_0042824C;
extern void *D_004D6700[];

void func_0020A9F0(void *arg0, void *arg1)
{
  s8 *new_var;
  void **temp_a2;
  void *temp_a2_2;
  temp_a2 = *((void ***) (((s8 *) arg1) + 4));
  if (temp_a2 == ((void *) 0))
  {
    *((void **) (((s8 *) arg0) + 0x30)) = (void *) (*((void **) (((s8 *) arg1) + 0)));
  }
  else
  {
    new_var = (s8 *) arg1;
    *temp_a2 = *((void **) (new_var + 0));
  }
  temp_a2_2 = *((void **) (new_var + 0));
  if (temp_a2_2 == ((void *) 0))
  {
    *((void ***) (((s8 *) arg0) + 0x34)) = (void **) (*((void ***) (new_var + 4)));
  }
  else
  {
    *((void ***) (((s8 *) temp_a2_2) + 4)) = (void **) (*((void ***) (new_var + 4)));
  }
  D_004D6700[D_0042824C] = arg1;
  D_0042824C += 1;
  if (D_0042824C >= 0x100)
  {
    D_0042824C = 0;
  }
  *((s32 *) (((s8 *) arg0) + 0x38)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x38))) - 1);
}
