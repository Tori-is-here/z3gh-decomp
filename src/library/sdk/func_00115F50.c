#include "common.h"

typedef struct Node {
    struct Node *next;
    volatile s32 unknown_04;
    s32 (*function)(u32, s32, s32, s32);
    s32 argument;
} Node;

extern Node *D_00430380;

s32 func_00115F50(s8 arg0, u32 arg1, s32 arg2, Node *arg3)
{
    s32 result = arg3->function((((u32)arg3 << 4) | (arg0 & 0xFE)) | 1, arg1, arg2, arg3->argument);

    if (result)
        return result;
    arg3->next = D_00430380;
    arg3->unknown_04 = 0;
    D_00430380 = arg3;
    return -1;
}
