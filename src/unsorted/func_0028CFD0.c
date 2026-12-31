#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Node Node;

typedef struct Card {
    s32 unknown_00;
    s32 angle;
    s16 face;
    s16 unknown_0A;
} Card;

typedef struct Movie {
    u8 unknown_00[0x34];
    s16 next;
} Movie;

typedef struct Resource {
    u8 unknown_00[0x1C];
    void **table;
} Resource;

typedef struct Files {
    Resource *resource;
    u8 *textures;
    u8 unknown_008[0x10];
    Node *name;
    u8 unknown_01C[0xC];
    Node *text;
    u8 unknown_02C[0x10];
    Node *frame;
    u8 unknown_040[4];
    Card cards[41];
    Movie *movie;
    u8 unknown_234[0x28];
    s16 page;
    s16 shown_page;
    u8 index;
    u8 unknown_261;
    u8 state;
    u8 unknown_263;
    u8 unknown_264;
    u8 unknown_265[0x27];
    f32 time;
} Files;

typedef struct Task {
    u8 unknown_00[0x30];
    Files *files;
} Task;

extern u8 D_00422E10[][2];
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void func_0028A030(Files *), func_0028B880(Files *);
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(Node *, s32);
extern Node *acquire_render_record_node(void *, f32);
extern void func_0028C930();

static inline void use_textures(u8 *textures, s32 context)
{
    D_004282F8 = textures;
    D_00428300 = context;
    D_004282FC = 0;
    set_resource_translation_context(textures, context);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void show_page(Files *files)
{
    if (files->shown_page == files->page)
        return;
    files->shown_page = files->page;
    use_textures(files->textures, 0x7000);
    if (files->name != 0)
        collect_render_node_graph(files->name, 1);
    files->name = acquire_render_record_node(files->resource->table[D_00422E10[files->page][0]], 0.0f);
    if (files->text != 0)
        collect_render_node_graph(files->text, 1);
    files->text = acquire_render_record_node(files->resource->table[D_00422E10[files->page][1]], 0.0f);
    if (files->frame != 0)
        collect_render_node_graph(files->frame, 1);
    files->frame = acquire_render_record_node(files->resource->table[126], 0.0f);
}

void func_0028CFD0(Task *task)
{
    Files *files = task->files;

    func_0028A030(files);
    func_0028B880(files);
    files->time -= D_0042803C;
    if (!(files->time <= 0.0f))
        return;
    files->movie->next = files->cards[files->index].face;
    files->unknown_263 = 0;
    files->state = 2;
    files->unknown_264 = 2;
    show_page(files);
    set_task_callback(task, func_0028C930);
}
