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

void func_00108C78(System *, s32, s32);
s32 func_00107500(System *, s32);
s32 func_00108068(System *);

static __inline__ s32 step(System *system)
{
    s32 status = func_00107500(system, 0);
    s32 result = 0;
    if (status)
        result = func_00108068(system) != 0;
    return result;
}

s32 func_001077B8(Mpeg *arg0, s32 arg1, s32 arg2)
{
    s32 ended = 0;
    System *system = arg0->system;
    s32 result;
    if (arg2 == -1 || arg2 > arg1) {
        if (!system->unknown_08) {
            arg0->unknown_08 = 0;
            system->unknown_08 = 1;
        }
        result = step(system);
    } else {
        s32 command[8];
        result = func_00107500(system, 0);
        command[0] = 1;
        {
            System *system;
            if (arg0 != 0 && (system = arg0->system) != 0) {
                s32 (*function)(Mpeg *, s32 *, s32) = system->entries[command[0]].function;
                if (function) {
                    void *old = change_gp(system->entries[command[0]].gp);
                    function(arg0, command, system->entries[command[0]].argument);
                    change_gp(old);
                }
            }
        }
        ended = 1;
    }
    if (system->unknown_878)
        return 0;
    func_00108C78(system, system->unknown_128, system->unknown_04);
    if (system->unknown_184 != 3 && !ended)
        system->unknown_130 = system->unknown_130 == 0;
    arg0->unknown_08 = system->unknown_128 - system->unknown_C0;
    if (!system->unknown_130) {
        system->unknown_128++;
        system->unknown_04++;
    }
    return result;
}
