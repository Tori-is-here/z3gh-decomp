#include "common.h"

typedef struct Atexit {
    struct Atexit *next;
    s32 count;
    void (*functions[32])(void);
} Atexit;

typedef struct Reent {
    u8 pad_00[0x3C];
    void (*cleanup)(struct Reent *);
    u8 pad_40[0x108];
    Atexit *atexit;
} Reent;

extern Reent *D_003A6648;

void func_00100218(s32);

void func_00123738(s32 arg0)
{
    Atexit *entry;
    s32 i;

    for (entry = D_003A6648->atexit; entry != NULL; entry = entry->next)
        for (i = entry->count; --i >= 0;)
            entry->functions[i]();
    if (D_003A6648->cleanup != NULL)
        D_003A6648->cleanup(D_003A6648);
    func_00100218(arg0);
}
