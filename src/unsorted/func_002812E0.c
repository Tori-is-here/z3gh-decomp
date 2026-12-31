#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Setting {
    s8 values[12];
} Setting;

typedef struct Settings {
    u8 unknown_000[0x258];
    Setting settings[38];
} Settings;

typedef struct Panel {
    s8 mode;
    s8 is_active;
    s8 step_number;
    u8 unknown_03;
    s8 character;
    u8 unknown_05[2];
    u8 player;
    u8 unknown_08[3];
    s8 is_done;
    u8 unknown_0C[0x28];
    s32 window;
    u8 unknown_38[0x18];
    void *model;
    u8 unknown_54[8];
    f32 value;
    f32 goal;
    f32 step;
    u8 unknown_68[4];
    Setting setting;
    Settings *settings;
} Panel;

typedef struct Task {
    u8 unknown_00[0x1C];
    void *callback;
    u8 unknown_20[0x10];
    Panel *panel;
} Task;

typedef struct Models {
    u8 unknown_00[0x14];
    void **sources;
} Models;

typedef struct Resources {
    u8 unknown_00[8];
    Models *models;
    s32 context;
} Resources;

extern s32 D_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern Resources *D_004283B0;
extern s32 func_0031C240(s32);
extern void func_0031C300(s32);
extern void *memcpy(void *, const void *, u32);
extern void set_resource_translation_context(s32, s32);
extern void collect_render_node_graph(void *, s32);
extern void *build_render_node_from_source(void *, f32);
extern void func_00304560(s16, f32, f32);
extern void func_00286260(s16, f32, f32);
extern void func_002BE9D0(s16, f32, f32);
extern void func_00281910(void *);

static inline void set_resource_context(s32 context)
{
    D_004282F8 = context;
    D_00428300 = 0x3000;
    D_004282FC = 0;
    set_resource_translation_context(context, 0x3000);
    D_00427EB8 = 0;
}

static inline void fade(Task *task, f32 goal, f32 duration)
{
    Panel *panel = task->panel;

    panel->goal = goal;
    panel->step = (goal - panel->value) / duration;
    panel->value += panel->step;
    func_00304560(panel->player, goal, duration);
    func_00286260(panel->player, goal, duration);
    func_002BE9D0(panel->player, goal, duration);
}

static inline void show_model(Panel *panel)
{
    Resources *resources = D_004283B0;
    s32 index = (panel->player != 0) ^ 1;

    if (panel->is_active == 1)
        return;
    panel->is_active = 1;
    set_resource_context(resources->context);
    if (panel->model != NULL)
        collect_render_node_graph(panel->model, 1);
    panel->model = build_render_node_from_source(resources->models->sources[index], 0.0f);
}

/* Waits for a window to close, then takes over the chosen setting and shows the model. */
void func_002812E0(Task *task)
{
    Panel *panel = task->panel;

    if ((u8)func_0031C240(panel->window) != 4)
        return;
    {
        func_0031C300(panel->window);
        panel->window = 0;
        panel->mode = 4;
        panel->step_number = -1;
        panel->is_done = 0;
        memcpy(&panel->setting, &panel->settings->settings[panel->character], 12);
        show_model(panel);
        fade(task, 1.0f, 10.0f);
        set_task_callback(task, func_00281910);
    }
}
