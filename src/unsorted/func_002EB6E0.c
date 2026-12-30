#include "m2c_prelude.h"
#include "task_callback.h"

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

extern void func_001F3600(s32 steps, s32 mode);
extern void func_002EB3C0(tcb_record *task);
extern s32 query_sofdec_playback_state(s32 slot);
extern void *g_mode_reset_word_00428518;
extern u16 D_0058664E[];
extern u16 D_00586706[];

extern void func_002EB3C0();
extern s16 D_00427DC8;
void func_002EB6E0(tcb_record *task)
{
    s32 state;
    state = query_sofdec_playback_state(M2C_FIELD(g_mode_reset_word_00428518, s32 *, 0xC));
    switch (state) {
    case 1:
        return;

    case 2:
        if (!((*D_0058664E | *D_00586706) & 8)) {
            break;
        }

    default:

    case 0:
        func_001F3600(-1, 0);
        set_task_callback(task, func_002EB3C0);
        break;
    }

    if ((*D_0058664E | *D_00586706) & 2) {
        D_00427DC8 ^= 1;
    }
    func_002EB3C0(task);
}
