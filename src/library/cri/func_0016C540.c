#include "common.h"

typedef struct Work {
    s32 words[90];
} Work;

extern Work D_003CF8E8;
extern s32 D_003CF918;

s32 memcmp(const void *, const void *, u32);

void func_0016C540(void)
{
    Work *work = &D_003CF8E8;
    Work *same;

    do {
        same = &D_003CF8E8;
    } while (0);
    memcmp(same, &D_003CF8E8, sizeof(Work));
    D_003CF918++;
}
