/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

struct ThreadParam_r3157420 {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};
int CreateThread(struct ThreadParam_r3157420 *);
int func_0010B3A0(int, void *);
int ChangeThreadPriority(int, int);
void func_00158248(void *);
extern s32 D_003BEDD0[0x400];
extern s32 D_003C3DD8;
extern void *D_0042F8F0;
extern volatile s32 D_003BC544;
extern s32 D_003BC4C0;
void func_001588A0(void)
{
    struct ThreadParam_r3157420 param;

    param.entry = func_00158248;
    param.stack = D_003BEDD0;
    param.stackSize = sizeof(D_003BEDD0);
    param.initPriority = D_003C3DD8;
    param.gpReg = &D_0042F8F0;
    D_003BC544 = CreateThread(&param);
    D_003BC544;
    func_0010B3A0(D_003BC544, 0);
    ChangeThreadPriority(D_003BC544, D_003BC4C0);
}
