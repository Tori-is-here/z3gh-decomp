#include "background_render_callbacks.h"
#include "render_state_helpers.h"
#include "tiled_quad_packet.h"

#include <stdint.h>

extern void FUN_old_0013B0B0(uint32_t);
extern void FUN_old_0013B110(uint32_t);
extern void FUN_old_001F63B0(void);
extern void FUN_old_001F63C0(void);
extern void FUN_old_001F6450(void);
extern void FUN_old_001F65F0(void);
extern void FUN_old_001F6330(void);
extern void FUN_old_002CF820(void);
extern void FUN_old_001F6570(void);
extern void func_00134600(uint32_t, uint32_t);
extern void queue_zbuf_register_update(uint32_t, uint32_t);
extern void flush_render_packet_batch(void);
extern void func_001347C0(uint32_t);
extern void func_00134800(uint32_t, uint32_t);
extern void func_001347D0(uint32_t, uint32_t);
extern void set_render_control_flag_0x80(uint32_t);
extern void func_0012FD00(void);
extern void FUN_old_001F64E0(void);

extern uint8_t background_mode_byte(void);


extern uint32_t background_render_state(void);


/* Target 0x001F63B0 (2004 release). */
void background_noop_hook_old_001F63B0(void);


/* Target 0x001F63C0 (2004 release). */
void background_noop_hook_old_001F63C0(void);


/* Target 0x001F9D80. */
void background_noop_hook_001F9D80(void)
{
}

/* Target 0x001F9310 (2004 release). */
void background_after_draw_callback(void);


/* Target 0x001F9360 (2004 release). */
void background_screen_effect_callback(void);


/* Target 0x001F93C0 (2004 release). */
void background_translucent_draw_callback(void);


/* Target 0x001F9600 (2004 release). */
void background_draw_callback(void);


/* Target 0x001F97A0 (2004 release). */
void background_main_callback(void);


/* Target 0x001FC600. The scene-record field meanings are unknown. */
void background_pre_draw_callback(void);


/* Target 0x001F9420 (2004 release). The three byte loads use lbu; their following bltz
 * branches are unreachable, which explains Ghidra's discarded-block notes. */
void background_post_draw_callback(void);
