#include "m2c_prelude.h"

typedef struct { u8 pad[0xA]; u8 a; u8 b; u8 pad2[0x1A]; u16 c; } Ent;
extern s32 D_0040BE50[];
extern u8 *D_004283A8;
extern Ent D_00496120[];
extern u8 D_0049612A[];

typedef struct { s32 x0; s32 x4; s32 x8; s16 xc; s16 pad; s32 x10; } Obj;

void func_002778B0(Obj *o, s32 arg1)
{
  Ent *e;
  u8 k;
  o->x4 = arg1;
  e = &D_00496120[arg1];
  if (o->x0 != 0x242) {
    if (e->c == 0) {
      o->x8 = D_0040BE50[e->a >> 4];
    } else {
      o->x8 = e->c * 100;
    }
    o->xc = D_0049612A[arg1 * 0x28] & 3;
  } else {
    o->x8 = 5000;
    o->xc = -1;
  }
  k = (*(u8 **)(D_004283A8 + 0x54))[arg1];
  switch (k) {
  case 0:
    o->x10 &= ~4;
    o->x10 |= 2;
    break;
  case 1:
    if (e->b & 8) {
      o->x10 &= ~2;
      o->x10 |= 4;
      break;
    }
  default:
    o->x10 &= ~6;
    break;
  }
  if (o->x0 == 0x242) {
    o->x10 &= ~6;
  }
}
