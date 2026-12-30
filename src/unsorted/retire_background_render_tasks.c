#include "m2c_prelude.h"

extern void *D_004D2844[], *D_004D2848[], *D_004D284C[], *D_004D2850[], *D_004D2854[], *D_004D2858[], *D_004D285C[];
extern void retire_tcb_record(void *);
extern void dispatch_scene_effect_callback_for_current_row(void);
extern void cleanup_callback_record_registry(void);
extern void func_0020BB50(s32, s32);
void retire_background_render_tasks(void)
{
    if (*D_004D2844) {
        retire_tcb_record(*D_004D2844);
        *D_004D2844 = 0;
    }
    if (*D_004D2848) {
        retire_tcb_record(*D_004D2848);
        *D_004D2848 = 0;
    }
    if (*D_004D284C) {
        retire_tcb_record(*D_004D284C);
        *D_004D284C = 0;
    }
    if (*D_004D2850) {
        retire_tcb_record(*D_004D2850);
        *D_004D2850 = 0;
    }
    if (*D_004D2854) {
        retire_tcb_record(*D_004D2854);
        *D_004D2854 = 0;
    }
    if (*D_004D2858) {
        retire_tcb_record(*D_004D2858);
        *D_004D2858 = 0;
    }
    if (*D_004D285C) {
        retire_tcb_record(*D_004D285C);
        *D_004D285C = 0;
    }
    dispatch_scene_effect_callback_for_current_row();
    cleanup_callback_record_registry();
    func_0020BB50(0x2000000, 1);
}
