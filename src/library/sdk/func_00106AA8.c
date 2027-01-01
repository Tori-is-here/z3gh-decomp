/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003A0E28: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003a0e28.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void func_00106C08(void *v);
extern int func_00104728(void *v, int n);
extern int func_00104810(void *v, int n);
extern int func_00106AA0(void *v, int n);
extern void func_00105FB0(void *v);
extern void func_00106260(void *v);
extern void func_00106300(void *v);
extern void func_00107DE0(int h, void *req);
typedef struct {
    int cmd;
    long pts;
    long dts;
} MpegCb;
typedef struct {
    char _pad0[0x160];
    int picture_coding_type;
    char _pad1[0x6D4];
    long pts;
    long dts;
    char _pad2[0x20];
    int cb;
    char _pad3[0xC];
    int stop;
} Mpeg;
int func_00106AA8(Mpeg *v)
{
    MpegCb req;
    unsigned int code;

    for (;;) {
        if (v->stop != 0)
            return -1;
        func_00106C08(v);
        while (func_00104810(v, 24) != 1 && v->stop == 0)
            func_00106AA0(v, 8);
        code = func_00104728(v, 32);
        switch (code) {
        case 0x1B3:
            func_00105FB0(v);
            break;
        case 0x1B8:
            func_00106260(v);
            break;
        case 0x100:
            func_00106300(v);
            req.cmd = 5;
            req.pts = -1;
            req.dts = -1;
            func_00107DE0(v->cb, &req);
            v->dts = req.dts;
            v->pts = req.pts;
            return v->picture_coding_type;
        case 0x1B7:
            return 0;
        }
    }
}
