#include "common.h"

typedef struct Result {
    s32 words[13];
} Result;

s32 func_001A2B58(void);
s32 func_001A2BC0(void);
s32 func_001A2CD8(void);
s32 func_001A2D48(void);
s32 func_001A2DB0(void);
s32 func_001A2E18(void);
s32 func_001A2E88(void);
s32 func_001A2EF8(void);
s32 func_001A2F60(void);
s32 func_001A2FD8(void);
s32 func_00191A60(void *, s32, s32 (*)(void));
s32 func_001A2C30(void *, s32, s32 *, s32 *);
s32 func_001A2058(void *, s32, s32 *);

void func_00191890(void *arg0, s32 arg1, Result *arg2)
{
    s32 count;

    arg2->words[0] = func_00191A60(arg0, arg1, func_001A2B58);
    arg2->words[1] = func_00191A60(arg0, arg1, func_001A2BC0);
    if (func_001A2C30(arg0, arg1 & 0xFF, &arg2->words[2], &arg2->words[3]) == 0) {
        arg2->words[2] = -1;
        arg2->words[3] = -1;
    }
    arg2->words[4] = func_00191A60(arg0, arg1, func_001A2CD8);
    if (func_001A2058(arg0, arg1 & 0xFF, &count) == 0)
        count = 0;
    arg2->words[5] = count != 0;
    if (count != 0) {
        arg2->words[6] = func_00191A60(arg0, arg1, func_001A2D48);
        arg2->words[7] = func_00191A60(arg0, arg1, func_001A2DB0);
        arg2->words[8] = func_00191A60(arg0, arg1, func_001A2E18);
        arg2->words[9] = func_00191A60(arg0, arg1, func_001A2E88);
        arg2->words[10] = func_00191A60(arg0, arg1, func_001A2EF8);
        arg2->words[11] = func_00191A60(arg0, arg1, func_001A2F60);
        arg2->words[12] = func_00191A60(arg0, arg1, func_001A2FD8);
    }
}
