#include "common.h"

typedef struct Pair {
    s32 first;
    s32 second;
} Pair;

typedef struct Entry {
    s32 key;
    char name[12];
} Entry;

extern void *volatile D_003C7D88;
extern s32 D_003C7D94;
extern Pair D_00436990[];
extern Entry D_00436AD0[];
extern char D_00436CD0[];

void *memset(void *, s32, u32);

void func_001631C8(void)
{
    s32 i;
    D_003C7D88;

    if (D_003C7D94 == 0) {
        for (i = 0; i < 40; i++) {
            D_00436990[i].first = 0;
            D_00436990[i].second = 0;
        }
        for (i = 31; i >= 0; i--)
            D_00436AD0[i].name[0] = 0;
        memset(D_00436CD0, 0, 9);
        D_00436CD0[0] = 0;
    }
    D_003C7D94++;
}
