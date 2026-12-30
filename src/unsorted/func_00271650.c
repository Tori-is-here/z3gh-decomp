#include "m2c_prelude.h"

void release_file_work_reference(s32);
typedef struct { s32 n; s32 a[64]; } S;
extern S D_00543B90;
extern s32 D_old_0058F5D4[];

void func_00271650(s32 arg0)
{
    s32 i;
    for (i = 0; i < D_00543B90.n; i++) {
        if (D_00543B90.a[i] == arg0) {
            release_file_work_reference(arg0);
            return;
        }
    }

    D_00543B90.a[D_00543B90.n] = arg0;
    D_00543B90.n = D_00543B90.n + 1;
}
