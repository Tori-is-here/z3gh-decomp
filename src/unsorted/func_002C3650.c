#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Task Task;

typedef struct Entry {
    s16 item;
    s16 label;
} Entry;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

typedef struct Menu {
    u8 unknown_000[0x38];
    Task *tasks_038[36];
    Task *task_0C8;
    u8 unknown_0CC[0x7C];
    Task *task_148;
    void *models_14C[3];
    void *models_158[4];
    void *models_168[28];
    void *request;
    void *node;
    u8 unknown_1E0[0x94];
    s32 unknown_274;
    s32 unknown_278;
} Menu;

extern Menu *g_mode_reset_word_004284DC;
extern Pad D_0058664E[];
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
extern s32 D_004C71A8[];
extern u32 D_004C6F0C[];
extern s32 func_00230260(void *);
extern void func_002BD7D0(u64, u8);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void func_002952A0(Task **, void **, void **, void **, Entry *, s32, s32, s32);
extern void collect_render_node_graph(void *, s32);
extern void retire_tcb_record(Task *);
extern void func_002C3400(Task *);

static inline void play_sound(s32 id)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, id, 0);
}

static inline void mark_seen(void)
{
    if (D_004C71A8[0] < 32)
        D_004C6F0C[0] |= 1 << D_004C71A8[0];
}

void func_002C3650(Task *task)
{
    if (func_00230260(g_mode_reset_word_004284DC->request) != 0xFF)
        return;
    {
        s32 pad = D_0046A5D6[0];
        s32 buttons = D_0058664E[pad].buttons;

        if (buttons & 1) {
            func_002BD7D0(0x20000000000000, 1 << pad);
            return;
        }
        if (!(buttons & 0x5000))
            return;
        play_sound(5);
        mark_seen();
        {
            Entry entries[4] = {{547, 28}, {-32767, -1}, {255, 0}, {0, 0}};

            func_002952A0(g_mode_reset_word_004284DC->tasks_038, g_mode_reset_word_004284DC->models_14C,
                          g_mode_reset_word_004284DC->models_158, g_mode_reset_word_004284DC->models_168,
                          entries, g_mode_reset_word_004284DC->unknown_274,
                          g_mode_reset_word_004284DC->unknown_278, 0x600000);
        }
        if (g_mode_reset_word_004284DC->node != 0) {
            collect_render_node_graph(g_mode_reset_word_004284DC->node, 1);
            g_mode_reset_word_004284DC->node = 0;
        }
        if (g_mode_reset_word_004284DC->task_0C8 != 0) {
            retire_tcb_record(g_mode_reset_word_004284DC->task_0C8);
            g_mode_reset_word_004284DC->task_0C8 = 0;
        }
        retire_tcb_record(g_mode_reset_word_004284DC->task_148);
        g_mode_reset_word_004284DC->task_148 = 0;
        set_task_callback(task, func_002C3400);
    }
}
