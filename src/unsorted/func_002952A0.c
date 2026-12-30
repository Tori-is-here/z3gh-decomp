#include "m2c_prelude.h"

typedef struct Entry { s8 task; s8 model; s16 node; s16 record; s16 frame; } Entry;
typedef struct Model { u8 unknown_00[0x14]; void **sources; u8 unknown_18[4]; void **timelines; } Model;
typedef struct Task { u8 unknown_00[0x30]; s16 state; s16 frame; void *resource; s32 flags; void **node; s32 unknown_40, unknown_44; Model *model; f32 unknown_4C; s32 unknown_50; } Task;
extern void collect_render_node_graph(void *, s32);
extern void *build_render_node_from_source(void *, f32);
extern void *acquire_render_record_node(void *, f32);
extern Task *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void func_00294BA0();
static inline void clear_node(void **node)
{
    if (*node)
        collect_render_node_graph(*node, 1);
}
static inline void *build_node(Model *model, s32 record)
{
    return build_render_node_from_source(model->sources[record], 0.0f);
}
static inline void *acquire_node(Model *model, s32 record)
{
    return acquire_render_record_node(model->timelines[record], 0.0f);
}
static inline void set_model(Task *task, Model *model, s16 frame)
{
    task->model = model;
    task->frame = frame;
}
static inline void set_task(Task *task, s32 flags, void **node, void *resource)
{
    task->state = 0;
    task->resource = resource;
    task->flags = flags;
    task->frame = -1;
    task->node = node;
    task->unknown_40 = 0;
    task->unknown_44 = 0;
    task->unknown_4C = 1.0f;
    task->unknown_50 = 0;
}
static inline Task *get_task(Task **tasks, s8 number, s32 priority, s32 group)
{
    Task *task = tasks[number];
    if (task == 0)
    {
        task = register_tcb(func_00294BA0, 0, priority + number, 2, group, "# ACTDRAW #");
        tasks[number] = task;
    }
    return task;
}
void func_002952A0(Task **tasks, Model **models, void **resources, void **nodes, Entry *entry, s32 priority, s32 group, s32 flags)
{
    for (; entry->task != -1; entry++) {
        Task *task = get_task(tasks, entry->task, priority, group);
        clear_node(&nodes[entry->node]);
        if (entry->record & 0x8000)
            nodes[entry->node] = build_node(models[entry->model], entry->record & 0x7FFF);
        else
            nodes[entry->node] = acquire_node(models[entry->model], entry->record);
        set_task(task, flags + (entry->model << 16), &nodes[entry->node], resources[entry->model]);
        set_model(task, models[entry->model], entry->frame);
    }
}
