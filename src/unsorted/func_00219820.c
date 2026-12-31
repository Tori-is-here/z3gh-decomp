#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Args {
    f32 *position;
    s32 unknown_04[2];
    s32 command;
    s32 side;
    s32 part;
    u8 unknown_18[8];
    s16 kind;
    s16 unknown_22;
    s16 unknown_24;
} Args;

typedef struct Character {
    u8 unknown_0000[0x650];
    f32 points[16][4];
    u8 unknown_0750[0x18E0];
} Character;

typedef struct Render {
    u8 unknown_0000[0x830];
    Character characters[4];
} Render;

typedef struct State {
    s32 unknown_00[2];
    s32 active[2];
    s32 parts[2];
    void *records[2];
} State;

typedef struct Work {
    void *sources[98];
    State state;
} Work;

extern Work *D_004279D4;
extern Render *g_render_data_base;
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void set_record_word_0x38_to_minus_one(void *);
extern void func_00219200(Args *);
extern void func_00218B60(Args *);

static inline void create_record(Args *args)
{
    Work *work = D_004279D4;
    State *state = &work->state;
    void *source = work->sources[args->kind];

    if (source != 0)
        state->records[args->side] = create_ordered_resource_record_with_children(source, 0x4000002, 0);
}

void func_00219820(Args *args)
{
    State *state = &D_004279D4->state;
    Character *character;
    f32 position[4];
    s32 side = args->side;

    character = &g_render_data_base->characters[side];
    state->parts[side] = args->part;
    switch (args->command) {
    case 1:
        vu_copy(position, character->points[args->part]);
        args->position = position;
        args->kind = 12;
        args->unknown_22 = 0;
        args->unknown_24 = 0;
        create_record(args);
        state->active[args->side] = 1;
        break;
    case 2:
        if (state->records[args->side] != 0) {
            set_record_word_0x38_to_minus_one(state->records[args->side]);
            state->records[args->side] = 0;
        }
        state->active[args->side] = 0;
        break;
    case 3:
        if (state->records[args->side] != 0) {
            set_record_word_0x38_to_minus_one(state->records[args->side]);
            state->records[args->side] = 0;
        }
        func_00219200(args);
        vu_copy(position, character->points[args->part]);
        args->position = position;
        args->kind = 13;
        args->unknown_22 = 0;
        args->unknown_24 = 0;
        func_00218B60(args);
        state->active[args->side] = 1;
        break;
    }
}
