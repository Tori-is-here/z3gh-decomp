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

extern void func_002FF0A0(u8 *state);

void func_002FF1A0(tcb_record *context)
{
    func_002FF0A0((u8 *)context->rest[1]);
}
