#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Task Task;

typedef struct Item {
    s32 id;
    s32 unknown_04;
    s32 time;
    s32 delay;
    s32 unknown_10;
    s32 length;
    u8 unknown_18[0x18];
} Item;

typedef struct Group {
    s32 id;
    s32 unknown_04;
    s32 time;
    s32 unknown_0C;
    s32 values[8];
} Group;

typedef struct Resource {
    u8 unknown_00[0x1C];
    s32 *records;
} Resource;

typedef struct Work {
    u8 unknown_000[0x18];
    Task *task;
    u8 unknown_01C[8];
    Resource *resource;
    u8 unknown_028[0x2C];
    s32 mode;
    u8 unknown_058[0x38];
    Item items[8];
    Group group;
    Item last;
} Work;

typedef struct State {
    s32 step;
    s32 unknown_04;
    s32 mode;
    s32 next;
} State;

struct Task {
    u8 unknown_00[0x30];
    State state;
};

extern Work *D_0042838C;
extern f32 D_0042803C;
extern f32 D_004960D4[];
extern s32 D_0040BD94[];
extern void func_0026D430(void);
extern void func_0026D5A0(void);
extern s32 query_render_animation_mask(s32, f32);
extern void cleanup_audio_routes(s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern void func_0026E020(Task *);

static inline void start(s32 animation, s32 index)
{
    Item *item;
    s32 line;

    D_0042838C->items[6].unknown_10 = animation;
    item = &D_0042838C->items[5];
    item->unknown_10 = -1;
    item->time = 0;
    line = D_0040BD94[index];
    cleanup_audio_routes(1);
    set_audio_route_gain(1, D_004960D4[0]);
    set_audio_route_state(1, 0);
    request_audio_resource_on_route(1, line | 0x20000, 0);
}

static inline s32 get_mask(void)
{
    s32 mask = -1;
    Resource *resource = D_0042838C->resource;

    mask &= query_render_animation_mask(resource->records[D_0042838C->items[2].id],
                                        D_0042838C->items[2].time * D_0042803C);
    mask &= query_render_animation_mask(resource->records[D_0042838C->group.id],
                                        D_0042838C->group.time * D_0042803C);
    return mask;
}

void func_0026F770(Task *task)
{
    State *state = &task->state;

    func_0026D430();
    func_0026D5A0();
    if (get_mask() == 0xFF) {
        switch (D_0042838C->mode) {
        case 0:
            start(9, 0);
            break;
        case 1:
            start(10, 1);
            break;
        case 2:
            start(11, 2);
            break;
        }
        state->step = 0;
        state->mode = D_0042838C->mode;
        state->next = 3;
        set_task_callback(task, func_0026E020);
    }
}
