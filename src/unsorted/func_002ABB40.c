#include "m2c_prelude.h"

M2C_UNK func_002ABA80(void *arg);
extern f32 D_00428090;

typedef struct {
    s32 a;
    f32 b;
    f32 c;
    s32 d;
} T16;

s32 func_002ABB40(void *arg0, void *arg1)
{
    T16 v;
    f32 temp_f20;

    temp_f20 = *(*((f32 **) (((s8 *) arg1) + 0x2C)));
    v.a = 0;
    v.b = 0.0f;
    v.c = temp_f20;
    v.d = 0x3F800000;
    func_002ABA80(&v);
    v.a = 0;
    v.b = 2.0f + (D_00428090 - 60.0f);
    v.c = temp_f20;
    v.d = 0x3F800000;
    func_002ABA80(&v);
    return 3;
}
