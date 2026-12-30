#include "m2c_prelude.h"

extern M2C_UNK *D_00427F60;
extern s32 D_00427F64;
extern M2C_UNK D_00435800[];

s32 discard_vu_matrix_states(s32 arg0)
{
  u8 *tmp;
  D_00427F64 -= arg0;
  if (D_00427F64 < 0)
  {
    D_00427F64 = 0;
    D_00427F60 = &(*D_00435800);
    return 0;
  }
  tmp = D_00427F60;
  D_00427F60 = (tmp -= arg0 << 6);
  return -1;
}
