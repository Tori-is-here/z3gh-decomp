#include "m2c_prelude.h"

typedef struct { s64 a[3]; } S24;
s32 func_002D2B50(u8 *, S24 *);
extern S24 D_old_00456660;
typedef struct { u8 *p; u8 pad[0x1C]; s32 cnt; } G;
extern G *D_004284E8;

s32 func_002D3050(void)
{
    s16 sp20[12] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 8, 0, 0};
    s32 *cnt;
    u8 *v;
    u8 *a;
    cnt = &D_004284E8->cnt;
    v = D_004284E8->p;
    a = v + 0x1360;
    if (v[0xCB2] == 1 && func_002D2B50(a, (S24 *)sp20) != 0) {
        *cnt += 1;
    }
    return *cnt >= 1;
}
