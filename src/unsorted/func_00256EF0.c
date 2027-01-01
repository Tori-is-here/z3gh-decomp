#include "m2c_prelude.h"

typedef struct Move {
    u8 unknown_00[0x10];
    s16 kind;
} Move;

typedef struct Context {
    u8 unknown_00[0xC];
    Move *move;
} Context;

typedef struct Instance {
    u8 unknown_00[0x20];
    Context context;
} Instance;

extern void (*D_00409060[])(Context *);

/* Calls the function for the kind of a move. */
void func_00256EF0(Instance *instance)
{
    Context *context = &instance->context;

    D_00409060[context->move->kind](context);
}
