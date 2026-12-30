#include "m2c_prelude.h"

typedef struct Source { u8 unknown_00[0x14]; s32 value; u32 unknown_18; void **records; } Source;
typedef struct Work { Source *source; s32 number; Source *extra; s32 unknown_0C; void *task; f32 speed; s32 unknown_18; s32 unknown_1C; f32 time; s32 unknown_24; s32 value; void *node; f32 length; s32 unknown_34; s32 state; s32 unknown_3C; f32 position[4]; s32 unknown_50[4]; } Work;
extern Work *D_00428504;
extern s8 D_00428074;
extern char D_00426B08[], D_00426B18[];
extern void func_002DB600();
extern void release_pool_block(void *);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset(void *, s32, u32);
extern void retire_tcb_record(void *);
extern void collect_render_node_graph(void *, s32);
extern void *acquire_render_record_node(void *, f32);
extern void *register_tcb(void (*)(), void (*)(), u32, u32, u32, const char *);
static inline void release_work(void)
{
    if (D_00428504) {
        release_pool_block(D_00428504);
        D_00428504 = 0;
    }
}
static inline void reset_work(Work *work)
{
    if (work->task != 0) {
        retire_tcb_record(work->task);
        work->task = 0;
    }
    if (work->node) {
        collect_render_node_graph(work->node, 1);
        work->node = 0;
    }
}
void func_002DB610(Source *extra, Source *source, s32 number, s32 record)
{
    Work *work;

    if (D_00428504)
        release_work();
    D_00428504 = allocate_pool_block(sizeof(Work), 0, D_00426B08, 0x2AF0);
    memset(D_00428504, 0, sizeof(Work));
    work = D_00428504;
    reset_work(work);
    work->source = source;
    work->number = number;
    work->length = 30.0f;
    work->speed = D_00428074 != 3 ? 1.0f : 1.2f;
    work->state = 2;
    work->unknown_1C = 5;
    D_00428504->time = 0.0f;
    work->unknown_24 = 0;
    work->unknown_18 = 0;
    work->extra = extra;
    if (extra) {
        s32 offset = record * 4;

        work->value = work->extra->value;
        work->node = acquire_render_record_node(*(void **)(offset + (s32)source->records), 0.0f);
    } else {
        work->value = -1;
        work->node = 0;
    }
    work->position[0] = -100.0f;
    work->position[1] = -100.0f;
    work->position[2] = 0.0f;
    work->position[3] = 1.0f;
    work->unknown_50[0] = 0;
    work->task = register_tcb(func_002DB600, 0, 0xC000, 0x4000, 2, D_00426B18);
}
