/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef s32 (*CriVFn)(void *self, s32 a1, s32 a2, s32 *out);
typedef s32 (*CriVFn3)(void *self, s32 a1, s32 *out);
typedef struct CriObj {
    CriVFn *vtbl;
} CriObj;
s32 func_0018F550(CriObj *obj, s32 a1, s32 a2)
{
    s32 buf[4];
    s32 flag;

    flag = a1 == 0;
    obj->vtbl[6](obj, a1, a2, buf);
    ((CriVFn3)obj->vtbl[8])(obj, flag, buf);
    return buf[1];
}
