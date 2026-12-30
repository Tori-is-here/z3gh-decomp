#include "m2c_prelude.h"

typedef struct { f32 x, y, z; s32 c; s32 idx; s32 id; } Obj;
void func_0024CF70(s32, s32);
void func_00257490(s32, s32, f32 *);
typedef struct { u8 pad[0x8974]; s32 arr[1]; } Big;
extern Big *g_render_data_base;

s32 func_00262040(void *arg0, void *arg1)
{
  f32 v[4];
  Obj *o = *(Obj **)((u8 *)arg1 + 0x2C);
  s32 id = o->id;
  f32 z = o->z, y = o->y, x = o->x;
  s32 t = g_render_data_base->arr[o->idx];
  if (o->c == 1) {
    v[0] = z;
    v[1] = y;
    v[2] = x;
    v[3] = 1.0f;
    func_00257490(id, t, v);
  } else {
    func_0024CF70(id, t);
  }
  return 1;
}
