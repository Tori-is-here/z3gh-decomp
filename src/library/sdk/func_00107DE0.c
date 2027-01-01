#include "common.h"

struct Mpeg;

typedef struct Entry {
    s32 (*function)(struct Mpeg *, s32 *, s32);
    s32 argument;
    void *gp;
} Entry;

typedef struct System {
    s32 done;
    s32 unknown_04;
    s32 unknown_08;
    Entry entries[9];
    u8 pad_078[0x48];
    s32 unknown_C0;
    u8 pad_0C4[0x24];
    s32 unknown_E8;
    u8 pad_0EC[0x3C];
    s32 unknown_128;
    s32 unknown_12C;
    s32 unknown_130;
    u8 pad_134[0x50];
    s32 unknown_184;
    u8 pad_188[0x6F0];
    s32 unknown_878;
} System;

typedef struct Mpeg {
    u8 pad_00[8];
    s32 unknown_08;
    u8 pad_0C[0x34];
    System *system;
} Mpeg;

static __inline__ void *change_gp(void *gp)
{
    void *old;

    asm volatile("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

s32 func_00107DE0(Mpeg *arg0, s32 *arg1)
{
    s32 result = 0;
    System *system;
    if (arg0 && (system = arg0->system)) {
        s32 (*function)(Mpeg *, s32 *, s32) = system->entries[arg1[0]].function;
        if (function) {
            void *old = change_gp(system->entries[arg1[0]].gp);
            result = function(arg0, arg1, system->entries[arg1[0]].argument);
            change_gp(old);
        }
    }
    return result;
}
