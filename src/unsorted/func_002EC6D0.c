#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Node Node;

typedef struct Resource {
    u8 unknown_00[0x1C];
    s32 *records;
} Resource;

typedef struct Request {
    s32 unknown_00;
    s16 state;
    u8 unknown_06[0x4E];
    void *data;
} Request;

typedef struct Work {
    Request *model_request;
    Request *texture_request;
    Resource *resource;
    u8 *textures;
} Work;

typedef struct Panel {
    u8 unknown_00[2];
    s8 kind;
    u8 unknown_03;
    s8 state;
    u8 unknown_05[3];
    f32 time;
    s32 unknown_0C;
    Node *nodes[3];
} Panel;

typedef struct Task {
    u8 unknown_00[0x30];
    Panel *panel;
} Task;

extern Work *g_mode_reset_word_00428520;
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_004960D0[];
extern Node *acquire_render_record_node(s32, f32);
extern s32 dispatch_registered_resource_format(u8 *);
extern s32 func_00145040(s32, s32, s32, s32);
extern s32 func_00145200(s32, s32, f32);
extern void func_002EC5F0(Task *);
extern void release_file_request(Request *, s32);
extern void relocate_resource_graph(Resource *);
extern void set_resource_translation_context(u8 *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void create_nodes(Panel *panel)
{
    Work *work = g_mode_reset_word_00428520;
    use_textures(work->textures, 0x6000);
    {
        u32 last;
        s16 kind = panel->kind;
        s16 indices[3][2] = {{68, 72}, {66, 70}, {67, 71}};
        panel->nodes[0] = acquire_render_record_node(work->resource->records[indices[0][kind]], 0.0f);
        panel->nodes[1] = acquire_render_record_node(work->resource->records[indices[1][kind]], 0.0f);
        last = work->resource->records[indices[2][kind]];
        panel->nodes[2] = acquire_render_record_node(last, 0.0f);
    }
}

/* Opens a panel once its files are there: creates its pictures and plays a sound. */
void func_002EC6D0(Task *task)
{
    Panel *panel = task->panel;
    Work *work = g_mode_reset_word_00428520;
    if (work->textures == 0) {
        if (work->texture_request->state != 3)
            return;
        work->resource = work->model_request->data;
        work->model_request->data = 0;
        release_file_request(work->model_request, 0);
        work->model_request = 0;
        work->textures = work->texture_request->data;
        work->texture_request->data = 0;
        release_file_request(work->texture_request, 0);
        work->texture_request = 0;
        relocate_resource_graph(work->resource);
        dispatch_registered_resource_format(work->textures);
    }
    func_00145200(0, 0, D_004960D0[0]);
    if (D_004960D0[0] > 0.0f)
        func_00145040(0, 0, 21, 0);
    create_nodes(panel);
    panel->state = 1;
    panel->time = 30.0f;
    set_task_callback(task, func_002EC5F0);
}
