#include "m2c_prelude.h"

extern u8 *D_00427EA8;
extern u32 D_00428094, D_00428098, D_0042805C;
extern s8 D_00428084;
extern f32 D_0042808C, D_00428090, D_004280AC, D_004280B0;
extern int enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);

typedef struct {
    u64 dma_control;
    u64 dma_end;
    u64 gif_tag;
    u64 gif_registers;
    u64 scissor1;
    u64 scissor1_register;
    u64 scissor2;
    u64 scissor2_register;
} ScissorPacket;

void queue_gs_scissor_rect(const f32 *rect, u32 bypass_scaling)
{
    u64 scissor;
    ScissorPacket *packet;
    if (rect == NULL) {
        scissor = (((u64)D_00428094 - 1ULL) << 16) |
                  (((u64)D_00428098 - 1ULL) << 48);
    } else {
        u64 xmax_bits, horizontal_bits, partial_scissor;
        f32 xmin = rect[0];
        f32 ymin = rect[1];
        f32 xmax = rect[2];
        f32 ymax = rect[3];

        if (bypass_scaling == 0) {
            if (D_00428084 != 0) {
                xmin *= (f32)D_00428094 / D_004280AC;
                ymin *= (f32)D_00428098 / D_004280B0;
                xmax *= (f32)D_00428094 / D_004280AC;
                ymax *= (f32)D_00428098 / D_004280B0;
            } else {
                xmin *= (f32)D_00428094 / D_0042808C;
                ymin *= (f32)D_00428098 / D_00428090;
                xmax *= (f32)D_00428094 / D_0042808C;
                ymax *= (f32)D_00428098 / D_00428090;
            }
            if (D_0042805C & 2) {
                f32 center = 0.5f * (f32)D_00428094;
                xmin = center + (3.0f * (xmin - center)) / 4.0f;
                xmax = center + (3.0f * (xmax - center)) / 4.0f;
            }
        }
        xmax_bits = ((u64)xmax - 1ULL) << 16;
        horizontal_bits = (u64)xmin | xmax_bits;
        partial_scissor = ((u64)ymin << 32) | horizontal_bits;
        scissor = (((u64)ymax - 1ULL) << 48) | partial_scissor;
    }

    packet = (ScissorPacket *)D_00427EA8;
    packet->dma_control = 0x1300000011000000ULL;
    packet->dma_end = 0x5000000300000000ULL;
    packet->gif_tag = 0x1000000000008002ULL;
    packet->gif_registers = 0xE;
    packet->scissor1 = scissor;
    packet->scissor1_register = 0x40;
    packet->scissor2 = scissor;
    packet->scissor2_register = 0x41;
    enqueue_dma_transfer(0, 1, 1, 0, 0, (u32)packet & 0x0FFFFFFFU, 4, 0);
    ++packet;
    D_00427EA8 = (u8 *)packet;
}
