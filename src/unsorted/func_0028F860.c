/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/mc_opr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern s32 D_004285F8;
extern s32 D_004285FC;
extern s32 D_004283EC;
extern s32 D_00428444;
extern void func_0028DFB0(s32);
void func_00294200(u8 *arg0);
typedef struct McTask {
    u8 pad0[0x1C];
    void *func;  
} McTask;
#define MC_SETFUNC(t, f) (((McTask *)(t))->func = ((f) == NULL) ? NULL : (void *)(f))
void func_0028DFB0(s32 arg0);
extern void func_00294200(u8 *);
s32 func_0028E230(u8 *arg0, s32 arg1, char *arg2);
extern u8 D_0055EA80[];
void func_0028F600(void);
void func_0028F6B0(u8 *arg0);
typedef struct McDateTime {
    u8 resv2;
    u8 sec;
    u8 min;
    u8 hour;
    u8 day;
    u8 month;
    u16 year;
} McDateTime;
typedef struct McName {
    u8 name[32];
} McName;
typedef struct McDirEnt {
    McDateTime create;
    McDateTime modify;
    u32 size;
    u16 attr;
    u16 resv1;
    u32 resv2;
    u32 pdaAplNo;
    McName name;
} McDirEnt;
extern McDirEnt D_0055EA40;
extern char D_00422EA0[];
s32 func_0031F720(s32, s32, char *, void *, McDirEnt *, u32);
void func_0028F860(u8 *arg0) {
    McDirEnt *ent;

    switch (D_004285F8) {
    case 2:
    case 3:
        break;
    default:
        return;
    }

    ent = (McDirEnt *)func_0028E230(D_0055EA80, D_004285FC, NULL);
    if (ent != NULL) {
        D_0055EA40.create = ent->create;
        D_0055EA40.modify = ent->modify;
        D_0055EA40.size = ent->size;
        D_0055EA40.attr = ent->attr;
        D_0055EA40.resv1 = ent->resv1;
        D_0055EA40.resv2 = ent->resv2;
        D_0055EA40.pdaAplNo = ent->pdaAplNo;
        D_0055EA40.name = ent->name;

        if (func_0031F720(D_004283EC, 0, D_00422EA0, NULL, &D_0055EA40, 0) != 0) {
            func_0028DFB0(9);
            MC_SETFUNC(arg0, func_00294200);
            D_00428444 = (s32)func_0028F600;
        } else {
            func_0028DFB0(8);
            MC_SETFUNC(arg0, func_00294200);
            D_00428444 = (s32)func_0028F6B0;
        }
    } else {
        switch (D_004285FC) {
        case -4:
        case -5:
        case -2:
        case -6:
        case 0:
            func_0028DFB0(7);
            MC_SETFUNC(arg0, func_00294200);
            D_00428444 = (s32)func_0028F600;
            break;
        default:
            func_0028DFB0(9);
            MC_SETFUNC(arg0, func_00294200);
            D_00428444 = (s32)func_0028F600;
            break;
        }
    }
}
