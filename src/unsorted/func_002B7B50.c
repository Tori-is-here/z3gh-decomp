#include "m2c_prelude.h"

typedef struct {
    s8 pad_0[0x24];
    s32 unk_24;
} S_arg0;
typedef struct {
    s8 pad_0[0x10];
    s32 unk_10;
    s8 pad_14[0x10];
    s32 unk_24;
} S_new_var;

static inline s32 q(S_arg0 *a) { s32 n = a->unk_24; if (n > 0) { a->unk_24 = n - 1; return 3; } ((S_new_var *) a)->unk_10 = 0; return 1; }
s32 func_002B7B50(S_arg0 *arg0)
{
    return q(arg0);
}
