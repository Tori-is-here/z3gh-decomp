#include "m2c_prelude.h"

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_21B130.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: rewritten to match the Greatest Hits release. */
#include "m2c_prelude.h"

typedef struct Node Node;
typedef struct Task Task;

typedef struct Pictures {
    Node *nodes[3];
} Pictures;

struct Task {
    u8 unknown_00[0x30];
    Pictures pictures;
};

typedef struct Assets {
    u8 unknown_00[0x14];
    void **sources;
} Assets;

typedef struct Files {
    u8 unknown_0000[0x1070];
    s16 mode;
    u8 unknown_1072[0x7E];
    void *textures;
    s32 unknown_10F4;
    Assets *assets;
    u8 unknown_10FC[0x70];
    Task *main_task;
    Task *first_task;
    Task *picture_task;
    Task *last_task;
} Files;

extern Files *D_00427A04;
extern void *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern const char D_00421B18[];
extern const char D_00421B28[];
extern const char D_00421B38[];
extern const char D_00421B48[];
extern const char D_00421B58[];
extern Task *register_tcb(void (*)(), void (*)(), s32, s32, s32, const char *);
extern void *memset(void *, s32, u32);
extern void set_resource_translation_context(void *, s32);
extern void push_render_state_record(void *);
extern void load_default_render_state_record(void *);
extern void pop_render_state_record(void);
extern Node *build_render_node_from_source(void *, f32);
extern void func_0021D9D0(void);
extern void func_0021DA10(void);
extern void func_0021DA80(void);
extern void func_0021DAF0(void);
extern void func_0021DC00(void);
extern void func_0021DC60(void);
extern void func_0021DD30(void);
extern void func_002F3B00(void);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

/* Starts the tasks of a fight that do not run yet. Mode 6 uses its own ones and two pictures. */
void func_0021F0B0(void)
{
    Files *files = D_00427A04;
    s16 *mode = &files->mode;

    if (files->main_task == 0) {
        if (files->mode == 6)
            files->main_task =
                register_tcb(func_0021DC60, func_0021DC00, 0x5400, 0x1000, 0x2000002, D_00421B18);
        else
            files->main_task = register_tcb(func_0021DD30, 0, 0x5400, 0x1000, 0x2000002, D_00421B28);
    }
    if (files->first_task == 0)
        files->first_task = register_tcb(func_0021DAF0, 0, 0x3A00, 0x1000, 0x2000008, D_00421B38);
    if (files->picture_task == 0) {
        if (files->mode == 6) {
            Pictures *pictures;

            files->picture_task = register_tcb(func_0021DA10, 0, 0x3A80, 0x1000, 0x2000008, D_00421B48);
            pictures = &files->picture_task->pictures;
            memset(pictures, 0, sizeof(*pictures));
            use_textures(files->textures, 0x4001000);
            push_render_state_record(0);
            load_default_render_state_record(0);
            pictures->nodes[0] = build_render_node_from_source(files->assets->sources[0], 0.0f);
            pictures->nodes[1] = build_render_node_from_source(files->assets->sources[1], 0.0f);
            pop_render_state_record();
        } else {
            files->picture_task = register_tcb(func_0021DA80, 0, 0x3A80, 0x1000, 0x2000008, D_00421B48);
        }
    }
    if (files->last_task == 0)
        files->last_task = register_tcb(func_0021D9D0, 0, 0x3AF0, 0x1000, 0x2000008, D_00421B58);
    if (*mode == 4)
        func_002F3B00();
}
