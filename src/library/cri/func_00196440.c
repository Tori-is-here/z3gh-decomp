/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int rate;
    int drop;
    int hour;
    int minute;
    int second;
    int frame;
    int pad18;
    short pad1c;
    short field;
} SfdTC;
extern int D_0041EE10[];
extern int D_0041EBB8[];
extern int D_0041EBE0[];
extern int D_0041EC00[];
int func_00182C38(long long, int, int);
void func_00196440(long long pts, int prate, int drop, int tmpref, SfdTC *tc)
{
    int rate = D_0041EE10[prate];
    int rnd = D_0041EBB8[prate];
    const int *tbl;
    int fno;
    int hour;
    int ten;
    int min;
    int sec;
    int frm;
    int sec_tot;
    int total_minutes_cnt;

    fno = func_00182C38(pts, rate * 2, 22500000);
    tc->field = fno & 1;
    fno >>= 1;
    fno -= tmpref;
    fno = (fno > 0) ? fno : 0;
    tc->rate = prate;
    tc->drop = drop;
    if (drop != 0 && (rate == 29970 || rate == 59940)) {
        tbl = (rate == 29970) ? D_0041EBE0 : D_0041EC00;
        hour = fno / tbl[0];
        fno = fno % tbl[0];
        ten = fno / tbl[1];
        fno = fno % tbl[1];
        if (fno < tbl[2]) {
            min = 0;
            sec = fno / tbl[5];
            frm = fno % tbl[5];
        } else {
            fno -= tbl[2];
            min = fno / tbl[3] + 1;
            fno = fno % tbl[3];
            if (fno < tbl[4]) {
                sec = 0;
                frm = fno + tbl[7];
            } else {
                fno -= tbl[4];
                sec = fno / tbl[5] + 1;
                frm = fno % tbl[5];
            }
        }
        min += tbl[6] * ten;
    } else {
        sec_tot = fno / rnd;
        frm = fno % rnd;
        total_minutes_cnt = sec_tot / 60;
        sec = sec_tot % 60;
        hour = total_minutes_cnt / 60;
        min = total_minutes_cnt % 60;
    }
    tc->hour = hour;
    tc->minute = min;
    tc->second = sec;
    tc->frame = frm;
}
