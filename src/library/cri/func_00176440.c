#include "common.h"

typedef struct Block {
    s32 words[0x600];
} Block;

extern Block D_003DB3C8;

void func_00176440(Block *arg0) { *arg0 = D_003DB3C8; }
