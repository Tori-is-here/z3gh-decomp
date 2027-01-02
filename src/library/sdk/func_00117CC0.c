#include "common.h"

/* the next argument of a variable argument list */
#define VA(ap) (*(s32 *)((ap = (char *)ap + 8) - 8))

extern s32 D_00430900[16];
extern u8 D_00430940[];
extern void *D_003A4738;
extern void *D_003A473C;
extern s32 D_003A4750;
extern s32 D_003A4754;
extern s32 D_003A4758;
extern s32 D_003A475C;
extern s32 D_003A4760;
extern s32 D_003A4764;
extern void *D_003A4768;
extern void *D_003A476C;
extern void *D_003A4770;

s32 func_0010E1A8(void *, s32, s32, void *, s32, void *, s32, void *, void *);

static inline void *swap_gp(void *next)
{
    void *gp;

    __asm__ volatile("move %0, $28\n\tmove $28, %1" : "=&r"(gp) : "r"(next));
    return gp;
}

static inline void *get_gp(void)
{
    void *gp;

    __asm__ volatile("move %0, $28" : "=r"(gp));
    return gp;
}

s32 func_00117CC0(s32 wait, ...)
{
    void *args;
    s32 result;
    s32 command;
    s32 i;
    s32 mode;
    void *callback = 0;
    void *gp = 0;
    s32 old;
    s32 *reply;
    s32 size;
    u16 *data;
    s32 *p;

    args = (char *)__builtin_next_arg(wait) - 56;
    D_00430900[0] = (s32)D_00430900;
    command = VA(args);
    p = &D_00430900[1];
    for (i = 0; i < 6; i++) {
        *p++ = VA(args);
    }
    if (wait == 0) {
        mode = 1;
        callback = D_003A4738;
    } else {
        mode = 0;
    }
    old = 0;
    if (command == 0x8160) {
        if (D_00430900[1] == 0) {
            old = D_003A4750;
            D_003A4750 = D_00430900[2];
            D_003A475C = D_00430900[3];
            D_003A4768 = get_gp();
        } else {
            old = D_003A4754;
            D_003A4754 = D_00430900[2];
            D_003A4760 = D_00430900[3];
            D_003A476C = get_gp();
        }
    } else if (command == 0x8170) {
        old = D_003A4758;
        D_003A4758 = D_00430900[1];
        D_003A4764 = D_00430900[2];
        D_003A4770 = get_gp();
    }
    result = 0;
    if (command == 0x8130 || command == 0x81A0 || command == 0x81B0) {
        if (callback != 0) {
            gp = swap_gp(D_003A473C);
        }
        func_0010E1A8(D_00430940, command | D_00430900[1], mode, (void *)D_00430900[2], 64, D_00430900, 64, callback,
                      (void *)D_00430900[0]);
        if (callback != 0) {
            swap_gp(gp);
        }
        result = D_00430900[0];
    } else if (command == 0x8140) {
        if (callback != 0) {
            gp = swap_gp(D_003A473C);
        }
        func_0010E1A8(D_00430940, D_00430900[1] | 0x8140, mode, D_00430900, 64, (void *)D_00430900[2], 64, callback,
                      (void *)D_00430900[2]);
        if (callback != 0) {
            swap_gp(gp);
        }
    } else if (command == 0x81C0 || command == 0x81D0) {
        data = (u16 *)D_00430900[1];
        data[1] = D_00430900[2];
        if (command == 0x81D0) {
            *(s32 *)&data[2] = D_00430900[5];
        }
        reply = (s32 *)D_00430900[3];
        size = D_00430900[4];
        if (reply == 0) {
            reply = &result;
            size = 4;
        }
        if (callback != 0) {
            gp = swap_gp(D_003A473C);
        }
        func_0010E1A8(D_00430940, command, mode, (void *)D_00430900[1], (D_00430900[2] + 1) * 8, reply, size, callback,
                      D_00430900);
        if (callback != 0) {
            swap_gp(gp);
        }
        if (D_00430900[3] != 0) {
            result = *(s32 *)D_00430900[3];
        }
    } else if (command >= 0x9000 && command <= 0x90F0) {
        if (callback != 0) {
            gp = swap_gp(D_003A473C);
        }
        func_0010E1A8(D_00430940, command, mode, (void *)D_00430900[1], D_00430900[2], D_00430900, 16, callback, D_00430900);
        if (callback != 0) {
            swap_gp(gp);
        }
        result = D_00430900[0];
    } else {
        if (callback != 0) {
            gp = swap_gp(D_003A473C);
        }
        func_0010E1A8(D_00430940, command, mode, D_00430900, 64, D_00430900, 16, callback, D_00430900);
        if (callback != 0) {
            swap_gp(gp);
        }
        result = D_00430900[0];
    }
    if (command == 0x8160 || command == 0x8170) {
        result = old;
    }
    return result;
}
