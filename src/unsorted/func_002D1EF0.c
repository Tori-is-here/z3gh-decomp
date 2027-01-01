#include "m2c_prelude.h"

typedef struct Effect {
    u8 unknown_00[0x84];
    s16 kind;
} Effect;

typedef struct Context {
    Effect *effect;
    u8 unknown_04[0x36];
    s16 state;
} Context;

typedef struct Task {
    u8 unknown_00[0x30];
    Context *context;
} Task;

typedef struct Shared {
    u8 unknown_0000[0x4D86];
    s16 flags;
} Shared;

extern void (*D_0040F610[])(Context *);
extern Shared *g_shared_state_mask_context;

/* Runs the function for the kind of an effect when its state is set, then clears the state and two
 * shared flags. */
void func_002D1EF0(Task *task)
{
    Context *context = task->context;
    void (*update)(Context *) = D_0040F610[context->effect->kind];

    if (context->state != 0)
        update(context);
    context->state = 0;
    g_shared_state_mask_context->flags &= ~0x800;
    g_shared_state_mask_context->flags &= ~0x400;
}
