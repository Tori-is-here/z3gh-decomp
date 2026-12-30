#include "m2c_prelude.h"

typedef struct { float x, y, z, w; } Vec4;
typedef struct { Vec4 *pos; s32 dir; u8 pad[0x18]; s16 a; s16 b; } Arg;
typedef struct { u8 pad[8]; void *f8; void *fc; s32 r10; u8 pad2[0xc]; Vec4 v; u8 pad3[0x10]; s32 x20; s32 pad4; s32 x28; } Obj;

void func_0020C030(s32, Vec4 *, s32);
Obj *func_00217720(s32, s32);
void build_half_angle_quaternion(Vec4 *, Vec4 *, s32);
s32 create_ordered_resource_record_with_children(s32, s32, s32);
void memset_00125858(void *, s32, s32);
void normalize_vector3_in_place(s32);
extern Vec4 D_004048F0;
extern s32 *D_004279D4;
extern void func_00214940();
extern void func_00214B00();

void func_00218A10(Arg *arg0)
{
  Vec4 sp60;
  Vec4 sp50;
  Obj *o;
  s32 idx;
  s32 r;
  Vec4 *p;
  u8 *src;
  u8 *dst;
  o = func_00217720(-1, 0x10);
  idx = arg0->a;
  sp60 = D_004048F0;
  if (o != 0)
  {
    o->f8 = func_00214940;
    o->fc = func_00214B00;
    p = &o->v;
    memset_00125858(p, 0, 0x50);
    r = D_004279D4[idx];
    if (r != 0)
      o->r10 = create_ordered_resource_record_with_children(r, 0x04000002, 0);
    if (o->r10 != 0)
    {
      src = (u8 *)arg0->pos;
      dst = (u8 *)p;
      /* VU0 macro code */
      asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
      }
      normalize_vector3_in_place(arg0->dir);
      build_half_angle_quaternion(&sp50, &sp60, arg0->dir);
      func_0020C030(o->r10, &sp50, 0);
      ((s32 *)p)[8] = D_004279D4[arg0->b];
      ((s32 *)p)[10] = (arg0->b << 5) + 0x03001000;
    }
  }
}
