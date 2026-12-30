#include "m2c_prelude.h"
typedef union {u128 align; f32 f[4];} Vector;
typedef struct {u8 pad[12];f32 time;} Timer;
typedef struct {void *position;void *direction;u8 pad08[0x18];s16 type,slot;u8 pad24[8];} ShotRequest;
extern u8 *D_00428160,*D_004279D4;
extern s8 D_00428074;
extern void (*D_004212F4[])(ShotRequest *);
extern void *memset_00125858(void *,s32,u32);
extern void func_0020FA70(void *);
extern void retire_tcb_record(void *);
void func_00218C50(u8 *task)
{
    Timer *timer = (Timer *)(task + 0x30);
    s32 paused;
    u8 *scene_block;
    if (D_00428160)
        paused = *((s32 *)(D_00428160 + 0x892c));
    else
        paused = 0;
    if (paused == 0) {
        if (timer->time < 700.0f) {
            f32 step;
            if (D_00428160)
                step = *((f32 *)(D_00428160 + 0x8930));
            else
                step = (D_00428074 != 3) ? (1.0f) : (1.2f);
            timer->time += step;
        } else {
            retire_tcb_record(task);
            *((s32 *)(D_004279D4 + 0x1a8)) = 0;
            return;
        }
        {
            f32 step;
            if (!(timer->time < *((f32 *)(D_004279D4 + 0x1ac)))) {
                Vector position;
                Vector direction;
                ShotRequest request;
                {
                    Vector *out;
                    u8 *first;
                    u8 *scene;
                    u8 *peer;
                    f32 half;
                    u32 bits;
                    scene = D_00428160;
                    half = 0.5f;
                    out = &position;
                    peer = *((u8 **)(scene + 0x1b84));
                    first = scene + 0x830;
                    first += 0x650;
                    peer += 0x650;
                    asm volatile {
                        lqc2 vf1,0(first)
                        lqc2 vf2,0(peer)
                        mfc1 bits,half
                        qmtc2 bits,vf3
                        vsub.xyz vf2,vf2,vf1
                        vaddax.xyz acc,vf1,vf0x
                        vmaddx.xyz vf1,vf2,vf3x
                        sqc2 vf1,0(out)
                    }
                }
                memset_00125858(&request, 0, 0x2c);
                func_0020FA70(&direction);
                request.position = &position;
                request.direction = &direction;
                request.type = 0x12;
                request.slot = 0;
                D_004212F4[0](&request);
                if (D_00428160)
                    step = *((f32 *)(D_00428160 + 0x8930));
                else
                    step = (D_00428074 != 3) ? (1.0f) : (1.2f);
                *((f32 *)(D_004279D4 + 0x1ac)) += 15.0f * step;
            }
        }
    }
}
