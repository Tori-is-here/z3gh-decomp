#include "m2c_prelude.h"
#include "vu_inline.h"

void collect_render_queue_records(void *);
void flush_render_queue_records(void);
void pop_render_state_record(void);
void push_render_state_record(s32);
void set_render_record_value(void *, s32, f32);
void set_render_runtime_word_00231E00(s32);
void set_resource_translation_context(s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428480;
typedef struct { u8 pad[0x1C]; s16 word; } Runtime;
extern Runtime D_00496098;

static inline s16 runtime_word(volatile Runtime *p) { return p->word; }

void func_002A7F30(u8 *arg0)
{
    u8 *temp_s0;
    u8 *dst;
    s32 temp_a0;
    Runtime *new_var;
    temp_s0 = D_00428480;
    new_var = &D_00496098;
    set_render_runtime_word_00231E00(runtime_word(new_var));
    temp_a0 = *((s32 *)(temp_s0 + 0x50));
    D_004282F8 = temp_a0;
    D_00428300 = 0x860000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x860000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    push_render_state_record(0);
    set_render_record_value(*((void **)(temp_s0 + 0x54)), 1, *((s32 *)(temp_s0 + 0xF4)));
    if (arg0 != 0) {
        dst = *((u8 **)(*((u8 **)(temp_s0 + 0x54)) + 0x30)) + 0x50;
        vu_copy(dst, arg0);
    }
    collect_render_queue_records(*((void **)(temp_s0 + 0x54)));
    pop_render_state_record();
    if (*((s32 *)(temp_s0 + 0xF4)) >= 10000) {
        push_render_state_record(0);
        set_render_record_value(*((void **)(temp_s0 + 0x58)), 1, *((s32 *)(temp_s0 + 0xF4)) / 10000);
        if (arg0 != 0) {
            dst = *((u8 **)(*((u8 **)(temp_s0 + 0x58)) + 0x30)) + 0x50;
            vu_copy(dst, arg0);
        }
        collect_render_queue_records(*((void **)(temp_s0 + 0x58)));
        pop_render_state_record();
    }
    flush_render_queue_records();
}
