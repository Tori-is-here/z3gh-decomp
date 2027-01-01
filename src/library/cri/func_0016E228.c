#include "common.h"

typedef struct Group {
    s8 used;
    s8 unknown_01;
    s16 unknown_02;
    s32 count;
    void *first[2];
    void *second[4];
    s32 semaphore;
} Group;

extern s32 D_003D08D8;
extern s32 D_003D08D0;

void func_00166BA8(void *);
void func_0016D570(void *);
s32 func_00167438(s32, s32 *, s32, s32, s32);

void func_0016E228(Group *arg0)
{
    s32 i;
    s32 params[4];

    if (D_003D08D8 == 1 && D_003D08D0 <= 0) {
        arg0->used = 0;
        return;
    }
    for (i = 0; i < arg0->count; i++) {
        if (arg0->second[i] != NULL)
            func_00166BA8(arg0->second[i]);
    }
    params[0] = arg0->semaphore;
    func_00167438(9, params, 1, 0, 0);
    for (i = 0; i < arg0->count; i++) {
        if (arg0->first[i] != NULL)
            func_0016D570(arg0->first[i]);
    }
    arg0->used = 0;
}
