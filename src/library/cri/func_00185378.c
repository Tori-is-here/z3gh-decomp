#include "common.h"

typedef enum Setting { SETTING_NONE = -1, SETTING_DEFAULT } Setting;
typedef struct Input {
    Setting v[16];
} Input;

typedef struct Output {
    s32 v[12];
} Output;

s32 func_00185440(s32);
s32 func_00185480(s32);

void func_00185378(Input *arg0, Output *arg1)
{
    s32 a = arg0->v[0];
    s32 b = func_00185440(arg0->v[1]);
    s32 c = arg0->v[2];
    s32 d = arg0->v[3];
    s32 e = arg0->v[4];
    s32 f = arg0->v[5];
    s32 g = func_00185480(arg0->v[6]);

    arg1->v[8] = a;
    arg1->v[7] = b;
    arg1->v[0] = c;
    arg1->v[1] = d;
    arg1->v[2] = e;
    arg1->v[3] = f;
    arg1->v[4] = g;
    arg1->v[5] = arg0->v[9];
    arg1->v[6] = arg0->v[10];
    arg1->v[9] = arg0->v[14];
    arg1->v[10] = arg0->v[15];
    arg1->v[11] = arg0->v[11];
}
