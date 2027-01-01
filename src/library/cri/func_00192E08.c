/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdUoch_E700 {
    void *sj;
    void (*begin)(void *hn, int id);
    void (*end)(void *arg, int id);
    void *arg;
} SfdUoch_E700;
typedef struct SfdPly_E700 {
    unsigned char pad[0x1C40];
    int userch;
} SfdPly_E700;
void func_0018F100(SfdPly_E700 *hn, int ch, int id, SfdUoch_E700 *uoch);
int func_00192EE0(void *sj, unsigned char *data, int len);
int func_00192E08(SfdPly_E700 *hn, int id, unsigned char *data, int len)
{
    SfdUoch_E700 uoch;
    int ret;
    void (*begin)(void *hn, int id);
    void (*end)(void *arg, int id);
    void *arg;

    if (hn->userch == 8) {
        return 1;
    }
    func_0018F100(hn, hn->userch, id, &uoch);
    begin = uoch.begin;
    end = uoch.end;
    arg = uoch.arg;
    if (uoch.sj == 0) {
        return 1;
    }
    ret = func_00192EE0(uoch.sj, data, len);
    if (ret == 1) {
        if (begin != 0) {
            begin(hn, id);
        }
        if (end != 0) {
            end(arg, id);
        }
    }
    return ret;
}
