#include "m2c_prelude.h"
typedef struct S0 { char pad[4]; s16 state; char pad2[0x3a]; void *p40; } S0;
typedef struct A0 { s32 *p0; char pad[0xc]; s32 p10; char pad2[4]; void *p18; S0 *p1C; } A0;
typedef struct A1 { s32 p0; char pad[0x28]; s32 *p2C; } A1;
M2C_UNK func_002B11B0();
M2C_UNK release_file_request();
s32 func_002B76C0(A0 *arg0, A1 *arg1)
{
  s32 *a3;
  s32 *a2;
  S0 *s0;
  a3 = arg0->p0;
  a2 = arg1->p2C;
  s0 = arg0->p1C;
  if (s0->state != 3)
    return 3;
  arg0->p10 = 0;
  {
    void *p = s0->p40;
    func_002B11B0(*a3, arg1->p0, *a2, p, *(s32 *)((u8 *)p + 0x50));
  }
  s0->p40 = 0;
  release_file_request(s0, 0);
  if (arg0->p18 != 0)
    release_file_request(arg0->p18, 0);
  arg0->p18 = 0;
  arg0->p1C = 0;
  return 1;
}
