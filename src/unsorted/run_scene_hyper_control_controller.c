#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct RenderRow {
    s8 slot, bank;
    s16 node, resource, options;
} RenderRow;

typedef struct {
    RenderRow rows[4];
} RenderList32;

typedef struct {
    RenderRow rows[5];
} RenderList40;

extern s32 func_00145040(s32 route, s32 opcode, s32 cue, s32 *result);
s32 func_00145200(s32 route, s32 opcode, f32 gain);
void func_00294FB0(void *task, s32 flags, void *bank, s32 key);
void func_00295010(void *task, void *bank, s32 key, s32 flags);
void func_002952A0(void *tasks, void *banks, void *map, void *nodes, void *params, s32 mode, s32 stack,
                   s32 flags);
void func_00298030(void);
void func_002B0460(void);
void func_002B0A00(s32 flags);
void func_002BC3E0(s32 mode, s32 *roster, s32 reserved, s32 flags);
void func_002BC660(s32 mode, s32 player, s32 selection, s8 *flags);
void func_002BC950(s32 mode, const s8 *unlock_flags, s32 arg2, s32 heap, s32 arg4);
void func_002BD7D0(u64 events, u8 ports);
void func_002C56F0(void *options, s32 mode);
void func_002C7BD0(void *mode);
void func_002C7C20(void);
void begin_fade_increment_with_callbacks(s32 speed, s32 after, s32 flags);
extern void collect_render_node_graph(void *node, s32 release);
typedef struct TaskRecord TaskRecord;
void retire_tcb_record(TaskRecord *record);
extern void func_00299A10(u8 *task);

typedef struct RenderLists {
    u8 unknown_00[16];
    RenderList40 value;
} RenderLists;

extern const RenderLists D_0040CEB0;

/* Native pad storage is eight 0xB8-byte records rooted at D_00586640. */
typedef struct {
    u8 prefix[0xC];
    u16 held, menu_flags, previous, navigation;
    u8 intermediate[0x58];
    u16 secondary_held, secondary_flags, secondary_previous, repeat_navigation;
    u8 tail[0x44];
} SceneControllerPad;

extern SceneControllerPad D_00586640[8];
extern u16 D_00586652[];
extern u16 D_005866B2[];
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
extern s8 D_004C6F10[];
extern s8 D_004C6F39[];

typedef struct Scene {
    u8 unknown_0000[0x11C0];
    f32 x;
    f32 y;
    f32 z;
    u8 unknown_11CC[8];
    s32 unknown_11D4;
    s32 unknown_11D8;
    u8 unknown_11DC[5];
    s8 costume;
    s8 unknown_11E2;
    s8 unknown_11E3;
    u8 unknown_11E4[3];
    s8 unknown_11E7;
    s8 cells[7];
    s16 selections[7];
    s32 profile;
} Scene;

/* The hyper-control state at 005AA5B0, after the task table at 005AA5A0. Its per-mode task slots
   are handed out by address, so calls may change any field: retail reloads them after calls. */
typedef struct HyperControlState {
    u8 *mode_tasks[3]; /* 0x00: one per mode */
    TaskRecord *tcb;   /* 0x0C */
    u8 pad10[0xC];
    u8 *banks[3];       /* 0x1C */
    M2C_UNK map[3];     /* 0x28 */
    M2C_UNK nodes[4];   /* 0x34 */
    void *render_graph; /* 0x44 */
    u8 pad48[0xC];
    Scene *scene; /* 0x54 */
    u8 pad58[0x18];
    s32 field_70; /* 0x70 */
    u8 pad74[0x10];
    s32 mode;              /* 0x84 */
    u8 *transition_source; /* 0x88 */
    s32 field_8C;          /* 0x8C */
    s32 field_90;          /* 0x90 */
    s32 field_94;          /* 0x94 */
    u8 pad98[0x1C];
    s32 field_B4; /* 0xB4 */
    u8 padB8[0x4];
    s32 field_BC; /* 0xBC */
} HyperControlState;

extern u8 *D_0055EC60[4]; /* task table, filled by func_002952A0 */
extern HyperControlState D_0055EC70;
extern void func_00297DA0(void);
extern void advance_hyper_control_mode_two_transition(u8 *);
extern void advance_hyper_control_scene_transition(u8 *);
extern void advance_hyper_control_task_when_ready(u8 *);
extern void finish_hyper_control_selection_load(u8 *);

extern void func_002A0DE0(s32);

static inline void play_sound(s32 id)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, id, 0);
}

static inline void close_graph(void)
{
    if (D_0055EC70.render_graph != 0) {
        collect_render_node_graph(D_0055EC70.render_graph, 1);
        D_0055EC70.render_graph = 0;
    }
    if (D_0055EC70.tcb != 0) {
        retire_tcb_record(D_0055EC70.tcb);
        D_0055EC70.tcb = 0;
    }
}

static inline void reset_task(s32 mode)
{
    func_00295010(D_0055EC70.mode_tasks[mode], D_0055EC70.banks[0], mode + 0x24, 0);
    func_00294FB0(D_0055EC70.mode_tasks[mode], 0, D_0055EC70.banks[0], mode + 0x24);
}

/* X */
/* Handles the buttons in the scene menu: leaves it, opens the chosen mode or moves to another one. */
void run_scene_hyper_control_controller(u8 *current_task)
{
    struct {
        s8 lead[5];
        s8 cells[7];
        s32 profile;
        s32 extra;
        void *optional;
        s32 selections[7];
    } options;

    s32 roster[8];

    s32 fade[12];

    RenderList40 quit_render;
    RenderList40 mode2_render;
    Scene *scene;
    s32 n;
    u8 *transition_source;
    s32 direction;
    s32 saved_scene_word;
    s32 prior_mode;
    s32 next_mode;
    u16 buttons;
    s32 port;
    func_00298030();
    port = D_0046A5D6[0];
    buttons = D_00586640[port].menu_flags;
    if (buttons & 1) {
        func_002BD7D0(((u64)0xC0040 << 32) | 0x40000, 1 << port);
        return;
    }
    if (buttons & 0x1008) {
        play_sound(5);
        func_002A0DE0(1);
        quit_render = D_0040CEB0.value;
        func_002952A0(D_0055EC60, D_0055EC70.banks, D_0055EC70.map, D_0055EC70.nodes, &quit_render, 0x9200,
                      0x20000, 0x300000);
        reset_task(1);
        reset_task(2);
        close_graph();
        set_task_callback(current_task, advance_hyper_control_task_when_ready);
        return;
    }
    if (buttons & 0x4000) {
        play_sound(3);
        switch (D_0055EC70.mode) {
        case 0:
            roster[0] = 0;
            for (n = 0; n < 7; n++) {
                if (((s16 *)((u8 *)D_0055EC70.scene + 0x11F0))[n] != -1)
                    roster[0]++;
                roster[n + 1] = ((s16 *)((u8 *)D_0055EC70.scene + 0x11F0))[n];
            }
            func_002BC950(0xB000, D_004C6F39, 0, 0x303000, 0);
            func_002BC660(0, D_0046A5D6[0], D_004C6F10[0], D_004C6F39);
            func_002BC3E0(0, roster, 0, 0);
            set_task_callback(current_task, finish_hyper_control_selection_load);
            return;

        case 1:
            scene = D_0055EC70.scene;
            options.lead[0] = D_004C6F10[0];
            options.lead[1] = scene->costume;
            options.lead[2] = scene->unknown_11E3;
            options.lead[3] = scene->unknown_11E2;
            options.lead[4] = scene->unknown_11E7;
            for (n = 0; n < 7; n++)
                options.cells[n] = scene->cells[n];
            options.profile = scene->profile;
            options.extra = 0;
            options.optional = 0;
            for (n = 0; n < 7; n++)
                options.selections[n] = scene->selections[n];
            func_002C56F0(&options, 1);
            fade[4] = 2;
            fade[5] = 0;
            func_002C7BD0(fade);
            begin_fade_increment_with_callbacks(0xA, (s32)func_00297DA0, 0);
            set_task_callback(current_task, func_00299A10);
            return;

        case 2:
            D_0055EC70.transition_source = 0;
            mode2_render = D_0040CEB0.value;
            mode2_render.rows[2].resource = 0x20;
            func_002952A0(D_0055EC60, D_0055EC70.banks, D_0055EC70.map, D_0055EC70.nodes, &mode2_render,
                          0x9200, 0x20000, 0x300000);
            reset_task(1);
            reset_task(2);
            close_graph();
            func_002B0A00(0x40000000);
            saved_scene_word = D_0055EC70.field_B4;
            D_0055EC70.field_70 = 0;
            D_0055EC70.field_BC = 0;
            D_0055EC70.field_90 = 0;
            D_0055EC70.field_8C = 0;
            D_0055EC70.field_B4 = 0;
            D_0055EC70.scene->unknown_11D4 = -1;
            D_0055EC70.scene->unknown_11D8 = -1;
            D_0055EC70.field_94 = 0;
            transition_source = D_0055EC70.transition_source;
            if (transition_source != 0) {
                D_0055EC70.scene->x = *((f32 *)(transition_source + 0x10));
                D_0055EC70.scene->z = *((f32 *)(D_0055EC70.transition_source + 0x18));
            }
            func_002C7C20();
            func_002B0460();
            set_task_callback(D_0055EC60[0], advance_hyper_control_scene_transition);
            D_0055EC70.field_B4 = saved_scene_word;
            set_task_callback(current_task, advance_hyper_control_mode_two_transition);
            return;
        }

        return;
    }
    direction = (D_00586652[port * 0x5C] | D_005866B2[port * 0x5C]) & 0x50;
    prior_mode = D_0055EC70.mode;
    switch (direction) {
    case 0x10:
        next_mode = (prior_mode + 2) % 3;
        break;

    case 0x40:
        next_mode = (prior_mode + 1) % 3;
        break;

    default:
        return;
    }

    play_sound(2);
    {
        s16 mode_render[16] = {4, 1, 34, -1, 4, 1, 31, -1, 7, 4, -32766, -1, 255, 0, 0, 0};
        ((RenderList32 *)mode_render)->rows[0].slot = (s8)(prior_mode + 4);
        ((RenderList32 *)mode_render)->rows[0].node = (s16)(prior_mode + 1);
        ((RenderList32 *)mode_render)->rows[1].slot = (s8)(next_mode + 4);
        ((RenderList32 *)mode_render)->rows[1].node = (s16)(next_mode + 1);
        func_002952A0(D_0055EC60, D_0055EC70.banks, D_0055EC70.map, D_0055EC70.nodes,
                      (RenderList32 *)mode_render, 0x9200, 0x20000, 0x300000);
        if (prior_mode != 0)
            reset_task(prior_mode);
        if (next_mode != 0) {
            reset_task(next_mode);
            func_00294FB0(D_0055EC70.tcb, 0, D_0055EC70.banks[0], next_mode + 0x24);
        }
        D_0055EC70.mode = next_mode;
    }
}
