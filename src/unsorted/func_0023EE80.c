#include "m2c_prelude.h"
s32 func_0021EA20(s32);
void *func_0021EA50();
M2C_UNK func_0021EA70();
s32 func_00243690();
M2C_UNK func_00258650();
M2C_UNK memset_00125858();
extern s32 D_00427A04;

typedef struct { float x, y, z; float a,b,c,d,e; s32 pad[4]; s32 flags; s32 tail[3]; } Params;
void func_0023EE80(s32 arg0)
{
    Params p;
    s32 index;
    s32 base;
    s32 *slot;
    void *obj;
    float x;
    base = D_00427A04;
    index = func_0021EA20(arg0);
    obj = func_0021EA50(index);
    func_0021EA70(index);
    memset_00125858(&p, 0, 0x40);
    slot = (s32 *)(index * 4);
    if (func_00243690(&p, arg0, *((s32 *)(((u8 *)slot) + base + 0x114C)), *((s16 *)(((u8 *)obj) + 0x4E)))) {
        if (arg0 & 1) {
            x = 323.0f;
        } else {
            x = 23.0f;
        }
        p.y = 404.0f;
        p.x = x;
        p.z = 0;
        p.b = (p.a = 1.0f);
        p.flags = 0x10000;
        p.c = 1.0f;
        p.d = 1.0f;
        p.e = 1.0f;
        func_00258650(*((s32 *)(((u8 *)slot) + base + 0x114C)), &p);
    }
}
