#include "m2c_prelude.h"

typedef struct { u8 pad[0x54]; s32 res; } FileReq;
typedef struct { FileReq *req[3]; } FileSet;
typedef struct {
  s16 state; s16 pad2; s16 f4; s16 pad6; s16 f8; s16 fA; s16 fC; s16 padE;
  s16 f10; s16 f12; s16 f14; s16 f16; s16 f18; s16 pad1A; f32 f1C;
  u8 pad20[0x240 - 0x20];
  s32 r0; s32 r1; u8 *r2;
} Work;

void func_00145040(s32, s32, s32, s32);
void func_00145200(s32 a0, s32 a1, f32 f12);
void func_002F81B0(Work *);
void func_002F83F0(Work *);
void func_002F8A10(Work *);
void func_002F8CD0(Work *, s32);
void func_002F8F40(Work *);
void func_002F90E0(Work *);
void dispatch_registered_resource_format(s32);
void release_file_request(FileReq *, s32);
void relocate_resource_graph(s32);
extern FileSet *D_00428548;
extern f32 D_004960D0[];
extern s16 D_00578812[];
extern s16 D_0057881E[];
extern s16 D_00578820[];
extern s16 D_00578822[];
extern s16 D_00578824[];
extern void func_002FA650();

void func_002FA6D0(u8 *arg0)
{
    Work *w = *((Work **)(arg0 + 0x30));
    FileSet *fs = D_00428548;
    u8 *p;
    s32 i;
    void (*fn)();
    if (*((s16 *)(((u8 *)fs->req[2]) + 4)) != 3) {
        return;
    }
    w->r0 = fs->req[0]->res;
    fs->req[0]->res = 0;
    release_file_request(fs->req[0], 0);
    fs->req[0] = 0;
    w->r1 = fs->req[1]->res;
    fs->req[1]->res = 0;
    release_file_request(fs->req[1], 0);
    fs->req[1] = 0;
    w->r2 = (u8 *)fs->req[2]->res;
    fs->req[2]->res = 0;
    release_file_request(fs->req[2], 0);
    fs->req[2] = 0;
    relocate_resource_graph(w->r0);
    dispatch_registered_resource_format(w->r1);
    func_00145200(0, 0, *D_004960D0);
    if (!(*D_004960D0 <= 0.0f)) {
        func_00145040(0, 0, 0x15, 0);
    }
    if (*D_00578812 != 0) {
        w->f8 = ((s16)((s64)(*D_00578812))) - 1;
    } else {
        w->f8 = 0;
    }
    *D_00578812 = w->f8 + 1;
    w->f10 = *D_00578822;
    w->f12 = *D_0057881E;
    w->f14 = *D_00578824;
    w->f16 = *D_00578820;
    func_002F8A10(w);
    w->fC = 0x17C;
    p = w->r2 + 0xC8;
    for (i = 0; i < 0x17C; i++) {
        if (w->fA < p[i * 0x20 + 2]) {
            w->fC = i;
            break;
        }
    }

    if (w->f8 == 0) {
        func_002F90E0(w);
        func_002F83F0(w);
        w->f18 = 4;
    } else {
        func_002F8CD0(w, 0);
        func_002F8F40(w);
        func_002F81B0(w);
        w->f18 = 4;
    }
    w->state = 2;
    w->f4 = 1;
    w->f1C = 30.0f;
    if (func_002FA650 == 0) {
        fn = 0;
    } else {
        fn = func_002FA650;
    }
    ((void (**)())arg0)[7] = fn;
}
