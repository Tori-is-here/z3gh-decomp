#include "common.h"

typedef struct Parts {
    s32 kind;
    s32 sign;
    s32 exponent;
    s32 pad_0C;
    u64 fraction;
} Parts;

void func_00121570(f64 *, Parts *);
f32 func_00121428(s32, s32, s32, u32);

f32 dptofp(f64 arg0)
{
    Parts parts;
    u32 fraction;

    func_00121570(&arg0, &parts);
    fraction = parts.fraction >> 30;
    if (parts.fraction & 0x3FFFFFFF)
        fraction |= 1;
    return func_00121428(parts.kind, parts.sign, parts.exponent, fraction);
}
