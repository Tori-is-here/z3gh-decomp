#include "common.h"

typedef struct Block {
    s32 words[0x225];
} Block;

void func_001912F0(Block *arg0, const Block *arg1) { *arg0 = *arg1; }
