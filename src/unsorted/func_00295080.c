#include "m2c_prelude.h"

typedef struct Entry {
    s8 task;
    s8 model;
    s16 node;
    s16 record;
    s16 frame;
} Entry;
typedef struct Model {
    u8 unknown_00[0x14];
    void **sources;
    u8 unknown_18[4];
    void **timelines;
} Model;
typedef struct Task {
    u8 unknown_00[0x30];
    u16 state;
    s16 frame;
    void *resource;
    s32 flags;
    void **node;
    s32 unknown_40;
    s32 unknown_44;
    Model *model;
    f32 unknown_4C;
    s32 unknown_50;
} Task;
extern void collect_render_node_graph(void *, s32);
extern void *build_render_node_from_source(void *, f32);
extern void *acquire_render_record_node(void *, f32);
extern Task *register_tcb(void *, void *, u32, u32, u32, const char *);
extern void func_00294BA0();
static inline void *acquire_node(u32 record, Model *model)
{
    return acquire_render_record_node(model->timelines[record], 0.0f);
}

static inline void set_model(Task *task, Model *model, u16 frame)
{
    task->model = model;
    task->frame = frame;
}

static inline void set_task(s16 state, Task *task, s32 flags, void **node, void *resource, u32 unknown_44)
{
    s32 value;
    task->state = state;
    value = -1;
    task->resource = resource;
    task->flags = flags;
    task->frame = value;
    task->node = node;
    value = 0;
    task->unknown_40 = value;
    task->unknown_44 = unknown_44;
    task->unknown_4C = 1.0f;
    task->unknown_50 = 0;
}

static inline Task *get_task(s32 priority, s32 number, Task **tasks, s32 group)
{
    Task *task = tasks[number];
    if (!task) {
        task = register_tcb(func_00294BA0, 0, priority + number, 2, group, "# ACTDRAW #");
        tasks[number] = task;
    }
    return task;
}

void func_00295080(Task **tasks, Model **models, void **resources, void **nodes, Entry *entry, s32 priority,
                   s32 group, u32 flags)
{
    for (; entry->task != -1;) {
        Task *task = get_task(priority, entry->task, tasks, group);
        if (nodes[entry->node] != 0)
            collect_render_node_graph(nodes[entry->node], 1);
        if (entry->record & 0x8000) {
            nodes[entry->node] =
                build_render_node_from_source(models[entry->model]->sources[entry->record & 0x7FFF], 0.0f);
        } else {
            nodes[entry->node] = acquire_node(entry->record, models[entry->model]);
        }
        {
            s32 model = entry->model;
            u32 unknown_40 = task->unknown_40;
            set_task(task->state, task, flags + (model << 16), &nodes[entry->node], resources[model],
                     task->unknown_44);
            task->unknown_40 = unknown_40;
        }
        set_model(task, models[entry->model], entry->frame);
        entry++;
    }
}
