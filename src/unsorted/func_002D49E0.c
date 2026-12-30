#include "m2c_prelude.h"

void memset_00125858(void *, s32, s32);
void register_tcb(void *, s32, s32, s32, s32, void *);
extern void func_002D42D0();
extern u8 D_00426758[];
extern u8 D_00426768[];
extern void (*const D_0040F6E0[])();
extern u8 *D_00428160;
typedef struct { s32 pad0[2]; s32 state; s32 pad1[3]; s32 x18; f32 x1C; u8 x20[16]; } Obj;
extern Obj *D_004284E8;
extern void func_002D42E0();

void func_002D49E0(void)
{
    Obj *o;
    if (D_004284E8 != 0) {
        memset_00125858(D_004284E8->x20, 0, 0x10);
        register_tcb(func_002D42E0, 0, 0x4200, 0x20, 0x400002, D_00426758);
        register_tcb(func_002D42D0, 0, 0x3B00, 0x20, 0x400008, D_00426768);
        o = D_004284E8;
        if (o != 0) {
            o->state = 0;
            o->x1C = -(*((f32 *)(D_00428160 + 0x8930)));
            o->x18 = 0;
            D_0040F6E0[o->state]();
        }
    }
}
