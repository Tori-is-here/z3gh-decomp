#include "common.h"

extern u8 D_00432240[0x700];

void initialize_runtime(void);
void service_gs_display_frame_work(void);
void update_file_service(void);
void func_0031F340(void);
void func_003208A0(void);
void begin_render_packet_frame(void);
void queue_gs_frame_state_packet(void);
void run_tcb_list_frame(void);
void service_sound_rpc_transfer(void);
void advance_pseudorandom_state(s32);
void func_0012F6F0(void);

/* Called by the startup code at 0x00100008. Never returns. */
void main(void) {
    initialize_runtime();
    for (;;) {
        service_gs_display_frame_work();
        memset(D_00432240, 0, sizeof(D_00432240));
        update_file_service();
        func_0031F340();
        func_003208A0();
        begin_render_packet_frame();
        queue_gs_frame_state_packet();
        run_tcb_list_frame();
        service_sound_rpc_transfer();
        advance_pseudorandom_state(0x20);
        func_0012F6F0();
    }
}
