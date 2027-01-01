/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010B038.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

struct ThreadParam_B038 {
    int status;
    void *entry;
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
struct SemaParam_B038 {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
typedef struct {
    int readIndex;
    int writeIndex;
} TopArg_B038;
extern int D_003A3018;
extern int D_00428CC0;
extern char D_004288C0[];
extern char D_0042F8F0[];
extern char D_004149B8[];
extern TopArg_B038 D_00428CC8;
void topThread(void *);
int CreateSema(struct SemaParam_B038 *);
int CreateThread(struct ThreadParam_B038 *);
int DeleteSema(int);
int func_0010B3A0(int, void *);
int GetThreadId(void);
int ChangeThreadPriority(int, int);
int func_0010B038(void)
{
    struct ThreadParam_B038 thread;
    struct SemaParam_B038 sema;

    if (D_003A3018 > 0)
        return -1;
    sema.initCount = 0;
    sema.maxCount = 255;
    sema.option = (unsigned int)D_004149B8;
    D_00428CC0 = CreateSema(&sema);
    if (D_00428CC0 < 0)
        return -1;
    thread.entry = topThread;
    thread.stack = D_004288C0;
    thread.stackSize = 0x400;
    thread.gpReg = D_0042F8F0;
    thread.initPriority = 0;
    thread.option = (unsigned int)D_004149B8;
    D_003A3018 = CreateThread(&thread);
    if (D_003A3018 < 0) {
        DeleteSema(D_00428CC0);
        return -1;
    }
    D_00428CC8.readIndex = 0;
    D_00428CC8.writeIndex = 0;
    func_0010B3A0(D_003A3018, &D_00428CC8);
    ChangeThreadPriority(GetThreadId(), 1);
    return D_003A3018;
}
