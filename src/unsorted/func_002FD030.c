#include "m2c_prelude.h"

void *allocate_pool_block(s32, s32, void *, s32);
void memset_00125858(void *, s32, s32);
void *register_tcb(void *, s32, s32, s32, s32, void *);
extern char D_00427028[];
extern char D_00427018[];
extern void *D_0042854C;
extern void func_002FCCA0();

typedef struct { u16 a[6]; } Row;

void *func_002FD030(void)
{
  u8 *p;
  u8 *t;
  s32 i;
  void *g = D_0042854C;
  *(void **)((u8 *)g + 0x18) = t = register_tcb(func_002FCCA0, 0, 0x4000, 8, 2, D_00427018);
  *(void **)(t + 0x30) = p = allocate_pool_block(0x178, 0, D_00427028, 0xC8);
  memset_00125858(p, 0, 0x178);
  *(s32 *)(p + 0x120) = 0x43700000;
  *(s32 *)(p + 0x124) = 0x42A00000;
  i = 0;
  do {
    *(u16 *)(p + 0x12C) = 0xFFFF;
    *(u16 *)(p + 0x12E) = 0xFFFF;
    *(u16 *)(p + 0x130) = 0xFFFF;
    *(u16 *)(p + 0x132) = 0xFFFF;
    *(u16 *)(p + 0x134) = 0xFFFF;
    *(u16 *)(p + 0x136) = 0xFFFF;
    i += 6;
    p += 0xC;
  } while (i < 0x24);
  return t;
}
