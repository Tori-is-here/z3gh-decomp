#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Archive { u8 unknown_00[0x14]; void **sources; } Archive;
typedef struct Request { u8 unknown_00[4]; s16 state; u8 unknown_06[0x4E]; void *data; } Request;
typedef struct Files { Request *archive_request; Request *texture_request; Archive *archive; u8 *textures; } Files;
typedef struct Menu {
    s16 state;
    s16 unknown_02;
    s16 unknown_04;
    u8 unknown_06[5];
    s8 side;
    u8 unknown_0C[0xA];
    s16 unknown_16;
    u8 unknown_18[4];
    f32 delay;
    u8 unknown_20[0x40];
    void *nodes[3];
} Menu;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern Files *D_00428574;
extern f32 D_004960D0[];
extern void set_resource_translation_context(u8 *, s32);
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
extern void *build_render_node_from_source(void *, f32);
extern void func_00317FD0(Menu *);
extern void func_003179E0(Menu *);
extern void release_file_request(void *, s32);
extern void relocate_resource_graph(void *);
extern void dispatch_registered_resource_format(void *);
extern void func_00318AA0();
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
static inline void open_nodes(Menu *menu, Files *files)
{
    s16 sources[2][2] = {{1, 7}, {8, 9}};

    menu->nodes[0] = build_render_node_from_source(files->archive->sources[sources[0][menu->side]], 0.0f);
    menu->nodes[1] = build_render_node_from_source(files->archive->sources[sources[1][menu->side]], 0.0f);
    menu->nodes[2] = build_render_node_from_source(files->archive->sources[0], 0.0f);
}
void func_00318C10(u8 *task)
{
    Files *files = D_00428574;
    Menu *menu = *(Menu **)(task + 0x30);

    if (files->textures == 0) {
        if (files->texture_request->state != 3)
            return;
        files->archive = files->archive_request->data;
        files->archive_request->data = 0;
        release_file_request(files->archive_request, 0);
        files->archive_request = 0;
        files->textures = files->texture_request->data;
        files->texture_request->data = 0;
        release_file_request(files->texture_request, 0);
        files->texture_request = 0;
        relocate_resource_graph(files->archive);
        dispatch_registered_resource_format(files->textures);
    }
    func_00145200(0, 0, D_004960D0[0]);
    if (D_004960D0[0] > 0.0f)
        func_00145040(0, 0, 0x15, 0);
    files = D_00428574;
    use_textures(files->textures, 0x4000);
    open_nodes(menu, files);
    func_00317FD0(menu);
    func_003179E0(menu);
    menu->unknown_16 = 4;
    menu->state = 3;
    menu->unknown_04 = 1;
    menu->delay = 30.0f;
    set_task_callback(task, func_00318AA0);
}
