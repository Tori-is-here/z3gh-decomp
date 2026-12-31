#include "m2c_prelude.h"

typedef struct Table {
    u8 unknown_00[0x1C];
    void **tracks;
} Table;

typedef struct Panel {
    u8 unknown_0000[0x1070];
    s16 mode;
    u8 unknown_1072[0x3E];
    s32 flags;
    u8 unknown_10B4[0xC];
    s16 parameter;
    s16 index;
    s16 request;
    s16 kind;
    u8 unknown_10C8[0xC];
    s16 cursors[4];
    s16 tops[4];
    u8 unknown_10E4[0x80];
    u8 *textures;
    Table *layout;
    u8 unknown_116C[0x10];
    void *task;
} Panel;

typedef struct Work {
    void *task;
    u8 unknown_04[6];
    s16 unknown_0A;
    u8 unknown_0C[8];
    s32 first;
    s32 second;
    u8 unknown_1C[0x1C];
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work work;
} Task;

typedef struct Child {
    u8 unknown_00[0x30];
    Work *work;
} Child;

typedef struct Item {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} Item;

typedef struct Status {
    u8 unknown_00[0x18];
    s32 count;
} Status;

typedef struct Actor {
    u8 unknown_0000[0x1544];
    void *records;
    u8 unknown_1548[0xAE8];
} Actor;

typedef struct Render {
    u8 unknown_0000[0x830];
    Actor actors[4];
} Render;

extern Render *g_render_data_base;
extern Panel *D_00427A04;
extern void (**D_00427A08[2])();
extern void (**D_00427A10[2])();
extern Item *D_00427A18[2];
extern Item D_00408570[];
extern u8 D_00541830[];
extern u8 D_00541850[];
extern void *D_00541820[];
extern s32 D_00541880[];
extern s32 D_00541894[];
extern void *D_00541898[];
extern s32 D_0054189C[];
extern volatile s32 D_005418A0[];
extern s32 D_005418A4[];
extern s32 D_005418AC[];
extern s32 D_005418B0[];
extern const char D_00421C10[];
extern const char D_00421C20[];
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_004960D0[];
extern void *memset(void *, s32, u32);
extern void set_resource_translation_context(u8 *, s32);
extern void *acquire_render_record_buffer(void *, f32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void retire_tcb_record(void *);
extern void *register_tcb(void (*)(), s32, s32, s32, s32, const char *);
extern s32 func_0021EA20(s32);
extern Status *func_0021EC40(s32);
extern void func_0021F870(s32 *, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_00229820(void);
extern void func_002285D0();
extern void func_00225410();
extern void *func_0031F190(void *, s32);
extern s32 func_0031EC60(void *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline s32 get_request(Panel *panel)
{
    if (panel->flags & 1)
        return -1;
    return panel->request;
}

static inline Item *get_item(Panel *panel)
{
    if (panel->index == -1) {
        if (panel->kind == 0)
            return D_00408570;
    }
    return &D_00427A18[panel->kind][panel->mode];
}

static inline void set_request(s32 index, s32 kind, s32 parameter, Panel *panel)
{
    panel->request = -1;
    panel->index = index;
    panel->parameter = parameter;
    panel->kind = kind;
}

static inline void set_count(Panel *panel, Work *work)
{
    D_00541894[0] = panel->cursors[panel->index];
    if (D_00541894[0] == 1) {
        D_005418AC[0] = work->first;
        D_005418B0[0] = work->second;
        D_005418A4[0] = 0;
        work->second = D_005418A0[0];
        work->unknown_0A = 0;
    }
}

/* Opens one of the lists of the pause menu, with the tasks that run and draw it. */
void func_002298F0(s32 index, s32 parameter, s32 kind)
{
    Panel *panel = D_00427A04;
    void (*update)();
    void (*draw)();
    Task *task;
    Work *work;
    Item *item;

    if (get_request(panel) == -1)
        return;
    panel->flags |= 1;
    memset(D_00541820, 0, 0xA0);
    D_00541880[0] = 1;
    use_textures(panel->textures, 0x4040000);
    D_00541820[0] = acquire_render_record_buffer(panel->layout->tracks[0], 0.0f);
    sample_render_track_d_from_segment_chain(0.0f, panel->layout->tracks[0], D_00541830, -1);
    sample_render_track_d_from_segment_chain(0.0f, panel->layout->tracks[14], D_00541850, -1);
    if (panel->task != 0)
        retire_tcb_record(panel->task);
    if (index == -1 && kind == 0) {
        draw = func_002285D0;
        update = func_00225410;
    } else {
        draw = D_00427A08[kind][panel->mode];
        update = D_00427A10[kind][panel->mode];
    }
    task = 0;
    if (draw == 0) {
        func_00229820();
    } else {
        task = register_tcb(draw, 0, 0x5420, 0x1000, 0x2000000, D_00421C10);
        panel->task = task;
    }
    work = 0;
    if (task != 0) {
        work = &task->work;
        memset(work, 0, 0x38);
        if (index != -1)
            work->second = func_0021EC40(func_0021EA20(index))->count;
    }
    if (work != 0) {
        if (update != 0 ? 1 : 0) {
            Child *child = register_tcb(update, 0, 0x3A90, 0x1000, 0x2000000, D_00421C20);

            work->task = child;
            child->work = work;
        }
    }
    set_request(index, kind, parameter, panel);
    item = get_item(panel);
    func_0021F870(&item->unknown_08, &item->unknown_0C);
    if (index != -1) {
        D_00541898[0] = func_0031F190(g_render_data_base->actors[index].records, index);
        D_005418A0[0] = func_0031EC60(D_00541898[0], 0);
        if (panel->tops[panel->index] < D_005418A0[0])
            D_0054189C[0] = panel->tops[panel->index];
        else
            D_0054189C[0] = 0;
        set_count(panel, work);
    }
    play_sound(0x15);
}
