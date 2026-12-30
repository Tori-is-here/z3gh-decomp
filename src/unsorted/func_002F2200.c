#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct { s32 k, a, b, c, d, e, f, g, h; s16 i; } Params;
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; } Slot;
s32 create_sofdec_playback_slot(Params *p);
void set_sofdec_playback_frame_parameters();
extern s32 D_0042795C;
extern void func_002F2120();

void func_002F2200(void *arg0)
{
    Params p;
    Slot *s;
    void *f;
    s = (Slot *)(((u8 *)arg0) + 0x30);
    p.k = 0x11;
    p.a = -1;
    p.b = 1;
    p.c = 0x100000;
    p.i = 0;
    p.d = 0x200;
    p.e = 0x1C0;
    p.f = 3;
    p.g = -1;
    p.h = D_0042795C;
    s->xC = create_sofdec_playback_slot(&p);
    s->x4 = 0x43700000;
    s->x10 = 0;
    set_sofdec_playback_frame_parameters(s->xC, 0xF7B, 1, -1);
    set_task_callback(arg0, func_002F2120);
}
