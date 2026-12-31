#include "m2c_prelude.h"

typedef struct Node Node;

typedef struct Group {
    u8 unknown_00[0x20];
    Node **nodes;
    u8 unknown_24[4];
} Group;

typedef struct Script {
    s32 *owner;
    u8 unknown_04[0xC];
    s32 (*callback)(struct Script *, void *);
    u8 unknown_14[0x1C];
    f32 time;
} Script;

typedef struct Arguments {
    f32 y, x;
    f32 time;
    s32 number;
    s32 group;
} Arguments;

typedef struct Command {
    u8 unknown_00[0x2C];
    Arguments *arguments;
} Command;

extern Group D_005713F0[][4];
extern void advance_render_animation_node(Node *, f32);
extern void apply_render_position_vector(f32 *);
extern void collect_render_queue_records(Node *);
extern s32 func_002B67A0(Script *, void *);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);

/* Script command: draws a node at a place on the screen for some time. */
s32 func_002B68A0(Script *script, Command *command)
{
    f32 position[4];
    Arguments *arguments = command->arguments;
    s32 slot = arguments->group;
    s32 owner = script->owner[0];
    Group *group = &D_005713F0[owner][slot];
    f32 x = arguments->x;
    f32 y = arguments->y;
    s32 number = arguments->number;
    f32 time = arguments->time;

    script->time = time;
    position[0] = x;
    position[1] = y;
    position[2] = 0.0f;
    position[3] = 1.0f;
    push_render_state_record(0);
    apply_render_position_vector(position);
    advance_render_animation_node(group->nodes[number], 1.0f);
    pop_render_state_record();
    collect_render_queue_records(group->nodes[number]);
    script->callback = func_002B67A0;
    return 3;
}
