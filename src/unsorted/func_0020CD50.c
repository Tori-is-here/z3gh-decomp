#include "m2c_prelude.h"

typedef struct {
  u8 pad[0xF0];
} Entry0F0;

extern Entry0F0 D_0051E290[];

void *func_0020CD50(s32 arg0)
{
  return &D_0051E290[arg0];
}
