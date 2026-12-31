#include "m2c_prelude.h"

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/mc_opr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: rewritten to match the Greatest Hits release. */
#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct {
    s16 year;
    s16 month;
    s16 day;
    s16 hour;
} Date;

typedef struct {
    s8 text[32];
} Name;

typedef struct {
    Date created;
    Date modified;
    s32 size;
    u16 flags;
    u16 unknown16;
    s32 unknown18;
    s32 unknown1C;
    Name name;
} Entry;

extern Entry *func_0028E230(Entry *, s32, void *);
extern void func_0028E100(void *, Entry *, s32);
extern void func_0028DFB0(s32);
extern s32 func_0031F500(s32, s32, const char *, void *, s32);
extern s32 func_0031F720(s32, s32, const char *, void *, void *, s32);
extern s32 func_0031F950(s32, s32, const char *, void *, u32);
extern void func_00294200(), func_00293570(), func_00292A70(), func_00291950(), func_002928C0();
extern void func_00290B20(), func_00290DC0(), func_00290C60(), func_00291D70(), func_00291E70();
extern Entry D_0055EA80[];
extern Entry D_0055EA40;
extern const char D_00422EA0[], D_00423010[], D_00422F90[], D_00422FB0[];
extern s32 g_card_status, g_card_result;
extern s32 D_00427C58, D_00428408, D_00428448;
extern void *D_00428410;
extern s32 D_004283EC, D_004283F4, D_004283F8;
extern TaskCallback D_00428444;

static inline void copy_entry(Entry *target, Entry *source)
{
    target->created = source->created;
    target->modified = source->modified;
    target->size = source->size;
    target->flags = source->flags;
    target->unknown16 = source->unknown16;
    target->unknown18 = source->unknown18;
    target->unknown1C = source->unknown1C;
    target->name = source->name;
}

void func_00292A80(void *task)
{
    Entry *entry;

    switch (g_card_status) {
    case 2:
    case 3:
        break;
    default:
        return;
    }
    entry = func_0028E230(D_0055EA80, g_card_result, 0);
    if (entry != 0) {
        copy_entry(&D_0055EA40, entry);
        switch (D_00427C58) {
        case 0:
            if (D_00428408 != 0)
                goto load;
            func_0028DFB0(20);
            set_task_callback(task, func_00294200);
            D_00428444 = func_00293570;
            D_004283F4 = 1;
            break;
        case 2:
        case 4:
        case 5:
            if (func_0031F720(D_004283EC, 0, D_00422EA0, 0, &D_0055EA40, 0) != 0) {
                if (D_00428408 != 0)
                    goto load;
                func_0028DFB0(24);
                set_task_callback(task, func_00294200);
                D_004283F8 = 3;
                D_00428444 = func_00292A70;
                D_004283F4 = 1;
            } else {
                set_task_callback(task, func_00291950);
            }
            break;
        case 8:
        case 9:
        case 10:
            if (func_0031F720(D_004283EC, 0, D_00422EA0, 0, &D_0055EA40, 0) == 0) {
                set_task_callback(task, func_00291950);
            } else {
                func_0028DFB0(43);
                set_task_callback(task, func_00294200);
                D_00428444 = func_002928C0;
            }
            break;
        }
    } else {
        switch (g_card_result) {
        case -2:
        case -4:
        case -5:
        case -6:
        case 0:
            switch (D_00427C58) {
            case 8:
            case 9:
            case 10:
                func_0028DFB0(7);
                set_task_callback(task, func_00294200);
                D_00428444 = func_002928C0;
                break;
            default:
                func_0028E100(task, D_0055EA80, g_card_result);
                break;
            }
            break;
        default:
            if (g_card_result < -10)
                goto failed;
            if (D_00428408 == 0) {
                switch (D_00427C58) {
                case 8:
                case 9:
                case 10:
                    func_0028DFB0(24);
                    set_task_callback(task, func_00294200);
                    D_00428444 = func_002928C0;
                    break;
                default:
                    func_0028DFB0(22);
                    set_task_callback(task, func_00294200);
                    D_004283F4 = 1;
                    D_00428444 = func_00293570;
                    break;
                }
            } else {
                func_0028E100(task, D_0055EA80, g_card_result);
            }
            break;
        }
    }
    return;
load:
    switch (D_00427C58) {
    case 0:
        func_0028DFB0(17);
        if (func_0031F500(D_004283EC, 0, D_00423010, D_0055EA80, 6) == 0) {
            set_task_callback(task, func_00290B20);
            return;
        }
        if (func_0031F500(D_004283EC, 0, D_00422F90, D_0055EA80, 6) == 0) {
            set_task_callback(task, func_00290DC0);
            return;
        }
        if (func_0031F500(D_004283EC, 0, D_00422FB0, D_0055EA80, 6) == 0) {
            set_task_callback(task, func_00290C60);
            return;
        }
        break;
    case 2:
    case 4:
    case 5:
        break;
    }
    if (func_0031F950(D_004283EC, 0, D_00422EA0, D_00428410, 0xD6C0) != 0) {
        set_task_callback(task, func_00291D70);
        D_00428448 = 0;
    } else {
        func_0028DFB0(17);
        set_task_callback(task, func_00294200);
        D_00428444 = func_00291E70;
    }
    return;
failed:
    func_0028DFB0(4);
    set_task_callback(task, func_00294200);
    D_004283F8 = 3;
    D_00428444 = func_002928C0;
}
