#include "m2c_prelude.h"

typedef union Vector {
    f32 v[4];

    struct {
        f32 x, y, z, w;
    } position;

    struct {
        f32 r, g, b, a;
    } color;
} Vector __attribute__((aligned(16)));

typedef struct Framebuffer {
    u64 page : 9;
    u64 rest : 55;
} Framebuffer;

typedef struct ClearPacket {
    u16 page;
} ClearPacket;

typedef struct Packet {
    u32 call_tag;
    void *call;
    u64 unknown_08;
    u64 dma_tag, direct;
    u64 gif_tag, gif_registers;
    u64 filter, filter_register;
    u64 texture, texture_register;
    u64 alpha, alpha_register;
} Packet;

typedef struct Fade {
    u8 unknown_00[0x1C];
    void (*callback)();
} Fade;

extern Fade *D_00428344;
extern f32 D_004280AC, D_004280B0;
extern u32 D_00428094, D_00428098, D_004280EC;
extern s32 D_00428030;
extern Packet *D_00427EA8;
extern Framebuffer D_00436710[], D_004365A0[];
extern u8 D_00413750[], D_00413770[];
extern void append_two_projected_render_records(void *, void *);
extern void append_vu_render_record(void *, void *);
extern void emit_render_packet_state(s32);
extern s32 enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
extern void fade_increment_tick();
extern void flush_render_packet_batch(void);
extern void func_001305F0(void);
extern void func_00136E80(s32, s32, void *, s32);
extern void func_00137320(s32, s32, void *, s32, u64, u64);
extern void func_00137930(s32, void *, s32, u64, u64);
extern void func_00138290(void *, void *);
extern void func_001383D0(void *, void *, void *, void *);
extern void prepare_dual_context_records(s32);
extern s32 update_render_state_token_pair(s32, s32);

/* Reads a value back from memory after it was stored. */
#define RELOAD(value) (*(volatile f32 *)&(value))

static inline void draw_triangle(Vector *first, Vector *second, Vector *third, Vector *light, Vector *dark)
{
    func_001383D0(first, light, second, dark);
    func_00138290(third, dark);
}

static inline f32 at_most(f32 value, f32 high)
{
    if (!(value <= high))
        value = high;
    return value;
}

/* A screen wipe: two triangles close the screen, then the picture on it is copied and split into four parts
 * that fly apart. */
void func_00263ED0(f32 time)
{
    s32 percent = 100.0f * time;

    if (percent < 20)
        return;
    if (percent > 100)
        percent = 100;
    if (percent <= 64) {
        if (D_00428344->callback != fade_increment_tick)
            return;
        {
            Vector first;
            Vector second;
            Vector corner;
            Vector light = {1.0f, 1.0f, 1.0f, 1.0f};
            Vector dark = {0.0f, 0.0f, 0.0f, 1.0f};
            f32 rate;
            f32 first_x;
            f32 second_x;

            rate = (percent - 20) / 20.0f;
            corner.v[1] = 112.0f;
            corner.v[2] = 0.0f;
            corner.v[3] = 1.0f;
            corner.v[0] = 0.0f;
            first.v[1] = 112.0f;
            first.v[2] = 0.0f;
            first.v[3] = 1.0f;
            first.v[0] = 639.0f * rate;
            second.v[1] = 112.0f;
            second.v[2] = 0.0f;
            second.v[3] = 1.0f;
            second.v[0] = 639.0f * (rate - 0.5f);
            first_x = first.v[0];
            second_x = second.v[0];
            if (!(second_x < 639.0f)) {
                first.v[0] = 639.0f;
                second.v[0] = 639.0f;
            }
            func_00136E80(1, 0x412, NULL, 0);
            draw_triangle(&first, &second, &corner, &light, &dark);
            corner.v[0] = 639.0f;
            corner.v[1] = 336.0f;
            corner.v[2] = 0.0f;
            corner.v[3] = 1.0f;
            second.v[2] = first.v[2] = RELOAD(corner.v[2]);
            second.v[1] = first.v[1] = RELOAD(corner.v[1]);
            second.v[3] = first.v[3] = RELOAD(corner.v[3]);
            first.v[0] = 639.0f - first_x;
            second.v[0] = 639.0f - second_x;
            if (639.0f - second_x <= 0.0f) {
                first.v[0] = 0.0f;
                second.v[0] = 0.0f;
            }
            emit_render_packet_state(-1);
            draw_triangle(&first, &second, &corner, &light, &dark);
            if (percent > 40) {
                f32 near;
                f32 far;

                rate = (percent - 40) / 15.0f;
                near = at_most(rate, 1.0f);
                corner.v[0] = 639.0f;
                corner.v[1] = 112.0f;
                first.v[0] = 639.0f - 319.0f * near;
                first.v[1] = 112.0f + 112.0f * near;
                far = at_most(rate - 0.5f, 1.0f);
                second.v[0] = 639.0f - 319.0f * far;
                second.v[1] = 112.0f + 112.0f * far;
                emit_render_packet_state(-1);
                draw_triangle(&first, &second, &corner, &light, &dark);
                near = at_most(rate, 1.0f);
                corner.v[0] = 0.0f;
                corner.v[1] = 336.0f;
                first.v[0] = 320.0f * near;
                first.v[1] = 336.0f + -112.0f * near;
                far = at_most(rate - 0.5f, 1.0f);
                second.v[0] = 320.0f * far;
                second.v[1] = 336.0f + -112.0f * far;
                emit_render_packet_state(-1);
                draw_triangle(&first, &second, &corner, &light, &dark);
            }
            flush_render_packet_batch();
        }
    } else {
        Vector black = {0.0f, 0.0f, 0.0f, 1.0f};
        Vector first;
        Vector second;
        Vector third;
        Vector first_uv;
        Vector second_uv;
        Vector third_uv;
        ClearPacket *clear;
        f32 y;
        Packet *packet;
        s32 saved;
        f32 rate;

        func_001305F0();
        clear = (ClearPacket *)((u32)D_00413770 | 0x20000000);
        if (D_00428030 != 0)
            clear->page = (D_00436710[0].page & 0x1FF) << 5;
        else
            clear->page = (D_004365A0[0].page & 0x1FF) << 5;
        packet = D_00427EA8;
        packet->call_tag = 0x50000000;
        packet->call = D_00413750;
        packet->unknown_08 = 0;
        packet->dma_tag = 0x60000004;
        packet->direct = 0x5000000400000000;
        packet->gif_tag = 0x1000000000008003;
        packet->gif_registers = 0xE;
        packet->filter = 1;
        packet->filter_register = 0x14;
        packet->texture = ((u64)D_00428094 / 64 << 14) | ((u64)D_004280EC * 12 / 4 / 64) | 0x2000000228000000;
        packet->texture_register = 6;
        packet->alpha = 0x8000000080;
        packet->alpha_register = 0x3B;
        D_00427EA8++;
        enqueue_dma_transfer(0, 1, 1, 1, (u32)packet & 0x0FFFFFFF, 0, 0, 0);
        func_001305F0();
        saved = update_render_state_token_pair(0, 0x30000);
        func_00137930(0x100, &black, -1, 0, 0);
        first.v[0] = 0.0f;
        first.v[1] = 0.0f;
        first.v[2] = 10000.0f;
        first.v[3] = 1.0f;
        second.v[0] = D_004280AC;
        second.v[1] = D_004280B0;
        second.v[2] = 10000.0f;
        second.v[3] = 1.0f;
        append_two_projected_render_records(&first, &second);
        flush_render_packet_batch();
        update_render_state_token_pair(0, saved);
        rate = (percent - 65) / 35.0f;
        func_00137320(1, 0x40000424, NULL, -1, 0, 5);
        y = -(rate * D_004280AC);
        first.v[0] = 0.0f;
        first.v[2] = 100.0f;
        first.v[3] = 1.0f;
        second.v[0] = 0.0f;
        second.v[2] = RELOAD(first.v[2]);
        second.v[3] = RELOAD(first.v[3]);
        first.v[1] = y;
        second.v[1] = y;
        second.v[1] += 112.0f;
        first_uv.v[0] = 0.0f;
        first_uv.v[1] = 0.0f;
        first_uv.v[2] = 1.0f;
        second_uv.v[0] = 0.0f;
        second_uv.v[1] = 64.0f;
        second_uv.v[2] = 1.0f;
        append_vu_render_record(&first, &first_uv);
        append_vu_render_record(&second, &second_uv);
        second.v[0] = first.v[0] = D_004280AC;
        second_uv.v[0] = first_uv.v[0] = D_00428094 - 0.5f;
        append_vu_render_record(&first, &first_uv);
        append_vu_render_record(&second, &second_uv);
        emit_render_packet_state(-1);
        first.v[0] = 0.0f;
        first.v[1] = 336.0f + rate * D_004280AC;
        second.v[0] = 0.0f;
        second.v[1] = first.v[1] + (D_004280B0 - 336.0f);
        first_uv.v[0] = 0.0f;
        first_uv.v[1] = 192.0f;
        second_uv.v[0] = 0.0f;
        second_uv.v[1] = D_00428098 - 0.5f;
        append_vu_render_record(&first, &first_uv);
        append_vu_render_record(&second, &second_uv);
        second.v[0] = first.v[0] = D_004280AC;
        second_uv.v[0] = first_uv.v[0] = D_00428094 - 0.5f;
        append_vu_render_record(&first, &first_uv);
        append_vu_render_record(&second, &second_uv);
        emit_render_packet_state(-1);
        first.v[1] = 112.0f;
        first.v[0] = -(rate * D_004280AC);
        second.v[1] = 112.0f;
        second.v[0] = first.v[0] + D_004280AC;
        third.v[0] = first.v[0];
        third.v[1] = 336.0f;
        third.v[2] = RELOAD(first.v[2]);
        third.v[3] = RELOAD(first.v[3]);
        first_uv.v[0] = 0.0f;
        first_uv.v[1] = 64.0f;
        second_uv.v[0] = D_00428094 - 0.5f;
        second_uv.v[1] = 64.0f;
        third_uv.v[0] = 0.0f;
        third_uv.v[1] = 192.0f;
        third_uv.v[2] = 1.0f;
        append_vu_render_record(&first, &first_uv);
        append_vu_render_record(&second, &second_uv);
        append_vu_render_record(&third, &third_uv);
        emit_render_packet_state(-1);
        first.v[0] = D_004280AC + rate * D_004280AC;
        first.v[1] = 336.0f;
        second.v[0] = first.v[0] - D_004280AC;
        second.v[1] = 336.0f;
        third.v[0] = first.v[0];
        third.v[1] = 112.0f;
        third.v[2] = RELOAD(first.v[2]);
        third.v[3] = RELOAD(first.v[3]);
        first_uv.v[0] = D_00428094 - 0.5f;
        first_uv.v[1] = 192.0f;
        second_uv.v[0] = 0.0f;
        second_uv.v[1] = 192.0f;
        third_uv.v[0] = first_uv.v[0];
        third_uv.v[1] = 64.0f;
        append_vu_render_record(&first, &first_uv);
        append_vu_render_record(&second, &second_uv);
        append_vu_render_record(&third, &third_uv);
        flush_render_packet_batch();
        prepare_dual_context_records(0);
    }
}
