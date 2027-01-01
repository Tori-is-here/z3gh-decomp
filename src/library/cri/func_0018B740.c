#include "common.h"

extern char D_00444EC0[];

void *memset(void *, s32, u32);
s32 vsprintf(char *, const char *, char *);
void func_0018B808(char *);

void func_0018B740(const char *arg0, ...)
{
    memset(D_00444EC0, 0, 0x100);
    vsprintf(D_00444EC0, arg0, (char *)__builtin_next_arg(arg0) - 56);
    func_0018B808(D_00444EC0);
}
