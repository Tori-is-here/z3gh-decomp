/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdBufEnt_A358 {
    unsigned char b[0x74];
} SfdBufEnt_A358;
typedef struct SfdBufInf_A358 {
    unsigned char b[0x20];
} SfdBufInf_A358;
int func_0018EB28(SfdBufInf_A358 *inf, char *data, int size, int extra);
void func_0018F008(unsigned char *body, SfdBufInf_A358 *inf, SfdBufEnt_A358 *ent, int n);
void func_0018EE58(SfdBufEnt_A358 *ent, int state, int flag);
int func_0018EA60(SfdBufEnt_A358 *ents, char **areas, int *sizes, int index, int extra)
{
    SfdBufInf_A358 inf;
    SfdBufEnt_A358 *ent = &ents[index];
    unsigned char *body = ent->b + 0x10;
    int size;
    int state;
    int flag;

    sizes += index;
    areas += index;
    size = *sizes;
    if (size == 0) {
        flag = 0;
        state = 4;
    } else {
        flag = 1;
        state = 5;
        if (func_0018EB28(&inf, *areas, size, extra) == 0) {
            return -1;
        }
        func_0018F008(body, &inf, ent, 1);
    }
    func_0018EE58(ent, state, flag);
    return 0;
}
