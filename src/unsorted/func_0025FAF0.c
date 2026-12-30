#include "m2c_prelude.h"

typedef struct { u8 pad[0x34]; s32 s34; u8 pad2[8]; f32 x40; f32 x44; } Obj;
extern Obj *D_00543284[];

s32 func_0025FAF0(void *arg0, void *arg1)
{
    s32 *p = *((s32 **)(((s8 *)arg1) + 0x2C));
    s32 a = p[0];
    s32 b = p[1];
    if (((Obj *)D_00543284[0]) != 0) {
        ((Obj *)D_00543284[0])->x40 = (f32)b;
        ((Obj *)D_00543284[0])->x44 = (f32)a;
        ((Obj *)D_00543284[0])->s34 = 4;
    }
    return 1;
}
