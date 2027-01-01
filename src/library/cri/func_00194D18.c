/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char *data;
    int len;
} SfdChunk;
typedef struct {
    SfdChunk ck0;
    SfdChunk ck1;
} SfdBufStat;
void *memcpy(void *, const void *, unsigned int);
unsigned int func_0017F170(unsigned char *);
char *func_00194FB0(SfdBufStat *, int, int *);
int func_00194D18(SfdBufStat *ring, int code, char *dlm)
{
    char tmp[4];
    int n;
    char *p;

    if (dlm == 0)
        return 1;
    if (dlm == ring->ck0.data)
        return 1;
    if (dlm >= ring->ck0.data && dlm < ring->ck0.data + ring->ck0.len) {
        n = dlm + 4 - (ring->ck0.data + ring->ck0.len);
        if (n > 0) {
            if (n > ring->ck1.len)
                return 1;
            memcpy(tmp, dlm, 4 - n);
            memcpy(tmp + 4 - n, ring->ck1.data, n);
        } else {
            __builtin_memcpy(tmp, dlm, 4);
        }
    } else if (dlm >= ring->ck1.data && dlm < ring->ck1.data + ring->ck1.len) {
        n = dlm + 4 - (ring->ck1.data + ring->ck1.len);
        if (n > 0)
            return 1;
        __builtin_memcpy(tmp, dlm, 4);
    } else {
        return 1;
    }
    switch (func_0017F170((unsigned char *)tmp)) {
    case 0x40:
    case 0x80:
        break;
    case 8:
        if ((code & 0x40) == 0)
            break;
        p = func_00194FB0(ring, 8, &code);
        if (p == 0 || p == dlm)
            return 1;
        break;
    case 4:
        if ((code & 0x48) == 0)
            break;
        p = func_00194FB0(ring, 4, &code);
        if (p == 0 || p == dlm)
            return 1;
        break;
    default:
        return 1;
    }
    return 0;
}
