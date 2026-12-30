typedef unsigned int u32;
typedef unsigned char u8;
extern u8 *D_00428160;
extern u32 D_004D27EC[4];
extern void func_0012FD00(void);
extern int update_render_state_token_pair(u32, u32);
extern void queue_zbuf_register_update(u32, u32);
extern void emit_tiled_quad_packet(float, int, float *, int, int, int);
extern void flush_render_packet_batch(void);
extern void set_render_control_flag_0x80(u32);
extern void push_vu_register_state(u32);
extern void pop_vu_register_states(u32);
extern void dispatch_record_word_14_when_0x8000_flag_set(void);
void background_post_draw_callback(void)
{
    float color[4];
    int saved;
    if (*((signed char *)(D_00428160 + 0x89b5)) == 1) {
        return;
    }
    func_0012FD00();
    if (*((float *)(D_00428160 + 0x896c)) > 0.0f) {
        color[0] = D_00428160[0x8968] / 255.0f;
        color[1] = D_00428160[0x8969] / 255.0f;
        color[2] = D_00428160[0x896a] / 255.0f;
        color[3] = *((float *)(D_00428160 + 0x896c));
        saved = update_render_state_token_pair(0, 0);
        update_render_state_token_pair(0, 0x33001);
        queue_zbuf_register_update(0, 1);
        emit_tiled_quad_packet(0.0f, 0x1900, color, -1, 0x44, 0);
        flush_render_packet_batch();
        queue_zbuf_register_update(0, 0);
        update_render_state_token_pair(0, saved);
    }
    set_render_control_flag_0x80(0);
    push_vu_register_state(0);
    if (D_004D27EC[0] & 1)
        dispatch_record_word_14_when_0x8000_flag_set();
    pop_vu_register_states(1);
}
