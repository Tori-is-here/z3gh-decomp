#include "m2c_prelude.h"

typedef struct { u8 b[16]; } __attribute__((aligned(16))) Q;
typedef struct { Q q[4]; } S64;

extern void (*D_004222A0[])(S64 *);

void func_002481B0(int arg0, S64 *arg1)
{
    S64 s;
    s = *arg1;
    if (arg0 >= 0 && arg0 < 10) {
        D_004222A0[arg0](&s);
    }
}
