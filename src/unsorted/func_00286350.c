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
    u8 opaque00[0x0C];
    s8 phase;
    u8 reserved0d;
    u16 flags;
    s16 resource_index;
    u8 reserved12[2];
    f32 elapsed;
} VisualResourceWork;

extern void func_00286150(tcb_record *);

void func_00286350(tcb_record *task, s16 resource_id)
{
    if (task != NULL) {
        ((VisualResourceWork *)(((u8 *)task) + 0x30))->phase = 0;
        ((VisualResourceWork *)(((u8 *)task) + 0x30))->resource_index = resource_id;
        ((VisualResourceWork *)(((u8 *)task) + 0x30))->elapsed = 0.0f;
        ((VisualResourceWork *)(((u8 *)task) + 0x30))->flags &= (u16)(~2);
        task->frame_callback = (func_00286150 == 0) ? (0) : (func_00286150);
    }
}
