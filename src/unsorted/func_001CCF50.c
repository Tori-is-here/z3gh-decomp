#include "m2c_prelude.h"

typedef struct Bank {
    s32 *values;
} Bank;

typedef struct Actor {
    u8 unknown_000[0xB88];
    Bank *bank;
    s16 *indices;
} Actor;

typedef struct Scene {
    u8 unknown_0000[0x8974];
    Actor *actors[2];
} Scene;

typedef struct Command {
    u8 unknown_00[0x2C];
    s32 *arguments;
} Command;

extern Scene *g_render_data_base;

static inline s32 get_argument(s32 number, Command *command)
{
    return command->arguments[number];
}

/* Script command: replaces one value in the table of a character. */
s32 func_001CCF50(void *script, Command *command)
{
    s32 number = get_argument(1, command);
    Actor *actor = g_render_data_base->actors[get_argument(3, command)];
    s32 index = actor->indices[number];
    s32 offset = index++ * 2;

    actor->bank->values[offset + 2] = get_argument(0, command);
    return 1;
}
