#include "m2c_prelude.h"

typedef struct {
    u8 unknown_00[4];
    s16 state;
} LoadState;

typedef struct {
    u8 unknown_00[4];
    s32 slot;
    u8 unknown_08[0xB4];
    LoadState *first;
    u8 unknown_C0[0x14];
    LoadState *second;
    s32 source;
} MenuState;

typedef struct {
    u8 unknown_00[0x1C];
    void (*callback)(void);
} Task;

extern MenuState *D_0042855C;
extern u8 D_0040D8A0[];

extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern s32 claim_tcb_callback_slot(s32, s32, s32);
extern void configure_view_projection_state(f32 *projection, f32, f32);
extern void fill_default_view_projection_parameters(f32 *projection);
extern void func_003112F0(s32 *);
extern void func_00311390(void);
extern void func_003115F0(void);
extern void func_003117C0(void);
extern void func_00312850(void);
extern void initialize_mode_render_state(void);
extern void set_tcb_callback_slot_source(s32 slot, s32 source);
extern void set_tcb_callback_slot_word_44(s32 slot, void *);
extern void set_tcb_callback_slot_word_48(s32 slot, void *);
extern void set_tcb_callback_slot_word_4c(s32 slot, void *);
extern void set_tcb_callback_slot_word_50(s32 slot, void *);
extern void set_tcb_callback_slot_word_54(s32 slot, void *);
extern void transform_four_vectors_with_two_global_matrices(void *);

static inline s32 is_loaded(LoadState *load)
{
    return load->state == 3 ? 1 : 0;
}
static inline void set_callback(Task *task, void (*callback)(void))
{
    task->callback = callback == 0 ? 0 : callback;
}

static inline void set_up_slot(void)
{
    MenuState *menu = D_0042855C;
    f32 projection[24];

    menu->slot = claim_tcb_callback_slot(0x3000, 1, 1);
    fill_default_view_projection_parameters(projection);
    configure_view_projection_state(projection, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(0);
    if (menu->slot != -1) {
        set_tcb_callback_slot_source(menu->slot, menu->source);
        set_tcb_callback_slot_word_44(menu->slot, D_0040D8A0);
        set_tcb_callback_slot_word_48(menu->slot, func_00311390);
        set_tcb_callback_slot_word_4c(menu->slot, func_003112F0);
        set_tcb_callback_slot_word_50(menu->slot, 0);
        set_tcb_callback_slot_word_54(menu->slot, 0);
    }
}

void func_00312880(Task *task)
{
    MenuState *menu = D_0042855C;

    if (is_loaded(menu->first)) {
        begin_fade_decrement_with_callbacks(-1, 0, 0);
    }
    if (!is_loaded(menu->second)) {
        return;
    }
    {
        initialize_mode_render_state();
        func_003117C0();
        set_up_slot();
        func_003115F0();
        set_callback(task, func_00312850);
    }
}
