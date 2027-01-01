/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdErrInf_D7A8 {
    void *func;
    void *obj;
    int code;
    int errcnt;
    int rcvcnt;
} SfdErrInf_D7A8;
typedef struct SfdLib_D7A8 {
    unsigned char pad[0x19C];
    SfdErrInf_D7A8 err;
} SfdLib_D7A8;
typedef struct SfdPly_D7A8 {
    unsigned char pad[0x98C];
    SfdErrInf_D7A8 err;
} SfdPly_D7A8;
extern SfdLib_D7A8 D_003DE8E0;
int func_00191F78(void *sfd);
int func_00191D58(void *h, int code);
int func_00191EB0(SfdPly_D7A8 *hn, SfdErrInf_D7A8 *out)
{
    if (hn == 0) {
        *out = D_003DE8E0.err;
    } else {
        if (func_00191F78(hn) != 0) {
            return func_00191D58(0, 0xFF000102);
        }
        *out = hn->err;
    }
    return 0;
}
