#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Request { u8 unknown_00[4]; s16 state; u8 unknown_06[0x4E]; void *data; } Request;
typedef struct Files { Request *archive; Request *textures; } Files;
typedef struct Panel { u8 unknown_00[0x30]; void *archive; void *textures; s32 state; s32 time; } Panel;
typedef struct Background { u8 unknown_00[0x30]; s32 number; s32 state; } Background;
typedef struct Window { u8 unknown_00[0x30]; void *archive; void *textures; u8 unknown_38[0xC]; s32 state; } Window;
typedef struct Work {
    void *archive;
    void *textures;
    Panel *panel;
    Background *background;
    Window *window;
    u8 unknown_14[8];
    s8 is_ready;
    s8 is_unlocked;
    s8 is_complete;
} Work;
extern Files *g_mode_reset_word_00428578;
extern s32 D_0042857C;
extern const char D_004276C8[], D_004276D8[], D_004276E8[];
extern void release_file_request(void *, s32);
extern void relocate_resource_graph(void *);
extern void dispatch_registered_resource_format(void *);
extern void *register_tcb(void (*)(), void (*)(), u32, u32, u32, const char *);
extern u32 func_002B0120(s32);
extern void func_002AFF00(void);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void func_0031A4A0(), func_0031A100(), func_00319A30(), func_0031AA40();
static inline s32 is_locked(s32 number)
{
    return !func_002B0120(number);
}
static inline void open_panel(Work *work)
{
    Panel *panel;

    work->panel = register_tcb(func_0031A4A0, 0, 0x2200, 8, 2, D_004276C8);
    panel = work->panel;
    panel->archive = work->archive;
    panel->textures = work->textures;
    panel->state = 0;
    panel->time = 0;
}
static inline void open_background(Work *work)
{
    Background *background;

    work->background = register_tcb(func_0031A100, 0, 0x2100, 8, 2, D_004276D8);
    background = work->background;
    background->state = 0;
    background->number = D_0042857C = -1;
}
static inline void open_window(Work *work)
{
    Window *window;

    work->window = register_tcb(func_00319A30, 0, 0x2300, 8, 2, D_004276E8);
    window = work->window;
    window->archive = work->archive;
    window->textures = work->textures;
    window->state = 0;
}
static inline void check_modes(Work *work)
{
    s16 modes[11] = {0, 2, 3, 4, 7, 10, 11, 12, 13, 17, 34};
    s32 i;

    for (i = 0; i < 11; i++) {
        if (!is_locked(modes[i])) {
            work->is_unlocked = 1;
            break;
        }
    }
    func_002AFF00();
    work->is_complete = 1;
    for (i = 0; i < 11; i++) {
        if (func_002B0120(modes[i]) == 0) {
            work->is_complete = 0;
            break;
        }
    }
}
void func_0031AD20(u8 *task)
{
    Files *files = g_mode_reset_word_00428578;
    Work *work = *(Work **)(task + 0x30);

    if (files->textures->state != 3)
        return;
    work->archive = files->archive->data;
    files->archive->data = 0;
    release_file_request(files->archive, 0);
    files->archive = 0;
    work->textures = files->textures->data;
    files->textures->data = 0;
    release_file_request(files->textures, 0);
    files->textures = 0;
    relocate_resource_graph(work->archive);
    dispatch_registered_resource_format(work->textures);
    open_panel(work);
    open_background(work);
    open_window(work);
    work->is_ready = 1;
    check_modes(work);
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    set_task_callback(task, func_0031AA40);
}
