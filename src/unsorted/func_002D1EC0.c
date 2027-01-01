#include "m2c_prelude.h"

typedef struct Effect {
    u8 unknown_00[0x84];
    s16 kind;
} Effect;

typedef struct Context {
    Effect *effect;
} Context;

typedef struct Instance {
    u8 unknown_00[0x20];
    Context context;
} Instance;

extern void (*D_0040F5F0[])(Context *);

/* Calls the function for the kind of an effect. */
void func_002D1EC0(Instance *instance)
{
    Context *context = &instance->context;

    D_0040F5F0[context->effect->kind](context);
}
