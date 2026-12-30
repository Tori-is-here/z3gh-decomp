#include "m2c_prelude.h"

extern s32 D_00427FEC;
extern s32 D_00427FF0;

void set_tcb_context_words(s32 arg0, s32 arg1)
{
  D_00427FEC = (unsigned int) arg0;
  D_00427FF0 = (D_00427FEC != 0) ? (arg1) : (0);
}
