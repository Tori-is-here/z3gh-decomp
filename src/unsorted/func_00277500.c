#include "m2c_prelude.h"

typedef struct { s16 x; s16 pad[9]; } E;
typedef struct {
  u8 pad[0x60];
  s32 a;
  s32 b;
  s32 c;
  s32 n;
  u8 pad2[0x18];
  E e[1];
} S;

extern S *D_004283A8;

s32 func_00277500(void)
{
    S *p = D_004283A8;
    s32 t0 = 0;
    s32 i;
    s32 v1;
    s32 a0;
    if (p->a == 0) {
        t0 = p->n;
    } else {
        for (i = 0; i < D_004283A8->n; i++) {
            if (p->e[i].x == p->a - 1) {
                t0++;
            }
        }
    }
    if (t0 == 0) {
        return 0;
    } else {
        v1 = t0 - 1;
        if (t0 >= 4) {
            v1 = 3;
        }
        i = p->c + 1;
        p->c = i;
        if (v1 < i) {
            D_004283A8->c = v1;
            if (t0 > 4) {
                a0 = t0 - 4;
                i = D_004283A8->b + 1;
                D_004283A8->b = i;
                if (i > a0) {
                    D_004283A8->b = a0;
                    return 0;
                }
                return 1;
            }
            return 0;
        }
        return 1;
    }
}
