#include "m2c_prelude.h"
#include "task_callback.h"

/* Shows the prompt of the result screen and leaves it when the button is pressed or the time is over. */
typedef struct Pad {
    u16 pressed;
    u8 unknown_02[0xB6];
} Pad;

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct State {
    u8 unknown_00[8];
    f32 time;
    u8 unknown_0C[0xC];
    s32 choices[3];
    s32 cursor;
    u8 unknown_28[0xC8];
    void *text;
} State;

extern s8 D_0046A5D6[];
extern u8 D_004C6F39[];
extern Pad D_0058664E[];
extern State *g_mode_reset_word_0042855C;
extern s32 call_sif_rpc_operation_0x14(s32);
extern void cleanup_audio_routes(s32);
extern void func_00289150(s32);
extern f32 func_002B7BA0(void);
extern void func_00310A70(Vector *, Vector *, void *, s32, u32);
extern void func_00311ED0(void *);

static inline void draw_prompt(void)
{
    Vector position;
    Vector color;

    position.x = 320.0f;
    position.y = 400.0f;
    position.z = 0.0f;
    position.w = 1.0f;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = 1.0f;
    if (0.0f < g_mode_reset_word_0042855C->time && g_mode_reset_word_0042855C->time < 200.0f)
        func_00310A70(&position, &color, g_mode_reset_word_0042855C->text, 2, 0x800000);
}

static inline s32 leave_screen(State *state, u32 pressed, void *task)
{
    if (!(pressed & 8) && state->time < 200.0f)
        return 0;
    func_00289150(D_004C6F39[state->choices[state->cursor]] == 0 ? 1 : 0);
    cleanup_audio_routes(1);
    call_sif_rpc_operation_0x14(0);
    set_task_callback(task, func_00311ED0);
    return 1;
}

void func_00311F70(void *task)
{
    State *state = g_mode_reset_word_0042855C;
    u32 pressed = D_0058664E[D_0046A5D6[0]].pressed;

    state->time += func_002B7BA0();
    draw_prompt();
    leave_screen(state, pressed, task);
}
