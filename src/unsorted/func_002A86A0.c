#include "m2c_prelude.h"

typedef struct State {
    u8 unknown_000[0x124];
    s32 stage;
    void *task;
    f32 time;
} State;
extern State *D_00428480;
extern s32 g_mode_reset_word_00428464;
extern s32 func_002A7A50(s32);
extern f32 func_002B7BA0(void);
extern void func_002A0EF0(s32, s32, s32);
extern void retire_tcb_record(void *);
void func_002A86A0(void *task)
{
    State *state = D_00428480;

    if (!state) {
        if (task)
            retire_tcb_record(task);
        return;
    }
    if (func_002A7A50(2))
        return;
    state->time += func_002B7BA0();
    if (state->time < 10.0f)
        return;
    if ((void *)g_mode_reset_word_00428464 == 0) {
        if (task)
            retire_tcb_record(task);
    } else {
        func_002A0EF0(0x3000, 0x4000, state->stage);
    }
    if (state->task) {
        retire_tcb_record(state->task);
        state->task = 0;
    }
}
