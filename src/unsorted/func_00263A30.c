#include "m2c_prelude.h"

void func_0020C220(s32 a, f32 *b, s32 c);
extern s32 D_00428340;
extern s32 D_00543410[];

typedef struct { f32 x, y, z; s32 idx; } Obj;

s32 func_00263A30(void *arg0, u8 *arg1)
{
    f32 v[4];
    Obj *o = *((Obj **)(arg1 + 0x2C));
    f32 z = o->z;
    f32 y = o->y;
    f32 x = o->x;
    s32 h = D_00543410[o->idx];
    if (D_00428340 != 0) {
        return 1;
    }
    if (((void *)h) != 0) {
        v[0] = z;
        v[1] = y;
        v[2] = x;
        v[3] = 1.0f;
        func_0020C220(h, v, 0);
    }
    return 1;
}
