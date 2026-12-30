#include "m2c_prelude.h"

void func_0022AA80(s32, void *);
void func_002481B0(s32, void *);
void retire_tcb_record(s32);
extern u8 *D_00428160;

void reset_character_animation_event_state(u8 *state, s32 retire)
{
    s32 action[13];
    s32 event[4];
    s32 task;
    *(state + 0x2010) = 0;
    event[0] = *((s32 *)(state + 0x1350));
    event[1] = *((volatile s8 *)(state + 0x2010));
    func_0022AA80(0x35, event);
    *((f32 *)(state + 0x17E4)) = -1.0f;
    if (retire && (task = *((s32 *)(state + 0x1AB4))) != 0) {
        retire_tcb_record(task);
        *((s32 *)(state + 0x1AB4)) = 0;
    }
    action[8] = *((s32 *)(state + 0x1350));
    action[9] = 2;
    func_002481B0(2, action);
}
