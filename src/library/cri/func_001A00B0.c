#include "common.h"

typedef struct Block {
    s32 words[15];
} Block;

void func_001A0160(Block *, s32);

void func_001A00B0(Block *arg0, Block *arg1)
{
    *arg0 = *arg1;
    func_001A0160(arg1, 0);
}
