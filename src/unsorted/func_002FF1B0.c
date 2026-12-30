#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    volatile u32 priority;
    void (*frame_callback)(tcb_record *);
    void (*retire_callback)(tcb_record *);
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};

typedef struct {
    u8 before_phase[0x0E];
    s16 phase;
    u8 before_timer[4];
    f32 remaining;
} RenderPhase;

extern f32 D_0042803C;
extern void func_002FF0A0(u8 *);
extern void func_002FF1A0(tcb_record *);

void func_002FF1B0(tcb_record *task)
{
    RenderPhase *const work = (RenderPhase *)task->rest[1];
    f32 remaining;
    func_002FF0A0((u8 *)work);
    remaining = work->remaining - D_0042803C;
    work->remaining = remaining;
    if (remaining <= 0.0f) {
        work->phase = 4;
        /* Preserve the original materialized-address guard. */
        task->frame_callback = func_002FF1A0 == 0 ? 0 : func_002FF1A0;
    }
}
