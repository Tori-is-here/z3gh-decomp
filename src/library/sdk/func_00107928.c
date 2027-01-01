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

    __asm__ volatile("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

static __inline__ void dispatch(Mpeg *mpeg, s32 *command)
{
    System *system;
    if (mpeg != NULL && (system = mpeg->system) != NULL) {
        s32 (*function)(Mpeg *, s32 *, s32) = system->entries[command[0]].function;
        if (function != NULL) {
            void *old = change_gp(system->entries[command[0]].gp);
            function(mpeg, command, system->entries[command[0]].argument);
            change_gp(old);
        }
    }
}

s32 func_00107500(System *, s32);
s32 func_00108068(System *);
s32 func_00106AA8(System *);
void func_00108BB8(Mpeg *);
void func_00108C78(System *, s32, s32);

s32 func_00107928(Mpeg *arg0, s32 arg1, s32 arg2)
{
    s32 command[8];
    System *system = arg0->system;
    s32 wanted;
    s32 last = 0;
    s32 result;
    system->unknown_130 = 0;
    if (arg2 == -1 || arg1 < arg2)
        last = 1;
    if (system->unknown_08 == 0) {
        arg0->unknown_08 = 0;
        system->unknown_08 = 1;
    }
    if (func_00107500(system, 0) != 0 && last != 0)
        func_00108068(system);
    if (system->unknown_878 != 0)
        return 0;
    system->unknown_130 = 1;
    if (func_00106AA8(system) == 0) {
        func_00108BB8(arg0);
        system->done = 1;
        return 0;
    }
    wanted = system->unknown_E8 != 1 ? 1 : 2;
    if (system->unknown_184 != wanted)
        return -1;
    {
        s32 found = 0;
        result = 0;
        if (func_00107500(system, 1) != 0)
            found = 1;
        if (found != 0 && last != 0) {
            if (func_00108068(system) != 0)
                result = 1;
        }
    }
    if (system->unknown_878 != 0)
        return 0;
    func_00108C78(system, system->unknown_128, system->unknown_04);
    system->unknown_130 = 0;
    arg0->unknown_08 = system->unknown_128 - system->unknown_C0;
    system->unknown_128++;
    system->unknown_04++;
    if (last == 0) {
        command[0] = 1;
        dispatch(arg0, command);
    }
    return result;
}
