#include "m2c_prelude.h"

void func_00286D90(void *);
extern void func_00287180();

typedef struct { s8 pad0[2]; s8 b2; s8 pad3[5]; s8 b8; s8 pad9[3]; s32 c; } S;

extern void func_002BC090();
void func_00287D70(void *arg0)
{
    S *s = *((S **)(((s8 *)arg0) + 0x30));
    s8 t = s->b2;
    switch (t) {
    case 1:

    case 2:

    case 3:
        break;

    default:
        return;
    }

    func_00286D90(s);
    func_002BC090(1);
    s->c = 0x41F00000;
    s->b2 = 4;
    s->b8 = 4;
    *((void **)(((s8 *)arg0) + 0x1C)) = (func_00287180 == 0) ? (0) : (func_00287180);
}
