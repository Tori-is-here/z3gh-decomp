#include "common.h"

static __inline__ void *get_gp(void)
{
    void *gp;

    __asm__ volatile("move %0, $28" : "=r"(gp));
    return gp;
}

static __inline__ void *change_gp(void *gp)
{
    void *old;
    __asm__ volatile("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp));
    return old;
}

typedef struct Entry {
    void (*volatile function)(s32, s32);
    s32 argument;
    void *gp;
    s32 unknown_0C;
} Entry;

extern Entry D_00430388[];
extern Entry *D_003A46E8;
extern s32 D_003A46EC;

void func_001164A8(s32 arg0, s32 arg1)
{
    Entry *entry;
    s32 count;
    void *old;
    if (arg0 != 0) {
        entry = D_00430388;
        count = 32;
    } else {
        entry = D_003A46E8;
        count = D_003A46EC;
    }
    old = get_gp();
    {
        s32 i;
        for (i = 0; i < count; i++) {
            if (entry[i].function != NULL) {
                change_gp(entry[i].gp);
                entry[i].function(arg1, entry[i].argument);
            }
        }
    }
    change_gp(old);
}
