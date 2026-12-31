#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector __attribute__((aligned(16)));

typedef struct Framebuffer {
    u16 page : 9;
    u16 unused : 7;
    u8 storage[350];
} Framebuffer;

typedef struct Packet {
    s128 dma_tag, gif_tag;
    u32 clamp[2];
    u64 clamp_register;
    u32 alpha_test[2];
    u64 alpha_test_register;
    u32 texture_function[2];
    u64 texture_function_register;
    u32 texture[2];
    u64 texture_register;
    u32 wrap[2];
    u64 wrap_register;
    u32 depth_test, unknown_74;
    u64 depth_test_register;
    u64 blend, blend_register;
    u32 color[2];
    u64 color_register;
    u32 first_uv, unknown_A4;
    u64 first_uv_register;
    u32 first, unknown_B4;
    u64 first_register;
    u32 second_uv, unknown_C4;
    u64 second_uv_register;
    u32 second, unknown_D4;
    u64 second_register;
    u32 last_test, unknown_E4;
    u64 last_test_register;
    u32 depth_buffer[2];
    u64 depth_buffer_register;
} Packet;

extern Framebuffer D_004365A0, D_00436710;
extern s32 D_00428030;
extern s8 D_00428088, D_00428128, D_004280D4, D_004280DC;
extern u32 D_00428094, D_00428098, D_0042809C, D_004280A4, D_004280A8, D_00428104, D_00428110;
extern s32 allocate_16byte_aligned_block(s32);
extern int enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);

/* Draws the other framebuffer over the whole screen, in one colour. */
void func_00132140(const Vector *color, s32 is_smooth)
{
    Vector scaled;
    Packet *packet;
    u32 base;

    if (D_00428128 != 0) {
        if (D_00428088 == 1) {
            if (D_00428030 != 0)
                base = (D_004365A0.page & 0x1FFU) << 5;
            else
                base = (D_00436710.page & 0x1FFU) << 5;
        } else {
            base = D_00428104 << 5;
        }
    } else {
        base = D_00428104 << 5;
    }
    {
        f32 x = 128.0f;
        f32 y = 128.0f;
        f32 z = 128.0f;
        f32 w = 128.0f;
        u32 a, b, c, d;
        Vector *dst = &scaled;

        asm volatile {
            mfc1 a, x
            mfc1 b, y
            mfc1 c, z
            mfc1 d, w
            lqc2 vf5, 0(color)
            qmtc2.ni a, vf1
            qmtc2.ni b, vf2
            qmtc2.ni c, vf3
            qmtc2.ni d, vf4
            vmulx.x vf5, vf5, vf1x
            vmulx.y vf5, vf5, vf2x
            vmulx.z vf5, vf5, vf3x
            vmulx.w vf5, vf5, vf4x
            sqc2 vf5, 0(dst)
        }
    }
    {
        Vector *dst = &scaled;
        Vector *src = &scaled;
        f32 limit = 255.0f;
        u32 bits;

        asm volatile {
            lqc2 vf1, 0(src)
            mfc1 bits, limit
            nop
            qmtc2.ni bits, vf2
            vminix.xyzw vf1, vf1, vf2x
            sqc2 vf1, 0(dst)
        }
    }
    {
        Vector *dst = &scaled;
        Vector *src = &scaled;
        f32 limit = 0.0f;
        u32 bits;

        asm volatile {
            lqc2 vf1, 0(src)
            mfc1 bits, limit
            nop
            qmtc2.ni bits, vf2
            vmaxx.xyzw vf1, vf1, vf2x
            sqc2 vf1, 0(dst)
        }
    }
    packet = (Packet *)(u32)allocate_16byte_aligned_block(sizeof(Packet));
    packet->dma_tag = 0x5000000F13000000000000006000000FULL;
    packet->gif_tag = 0x000000000000000E10AB40000000800EULL;
    packet->clamp[0] = 0;
    packet->clamp[1] = 1;
    packet->clamp_register = 0x4E;
    packet->alpha_test[0] = 0x80;
    packet->alpha_test[1] = 0x80;
    packet->alpha_test_register = 0x3B;
    if (is_smooth == -1 && D_00428094 == D_004280A4 && D_00428098 == D_004280A8)
        is_smooth = 0;
    if (is_smooth)
        packet->texture_function[0] = 0x61;
    else
        packet->texture_function[0] = 1;
    packet->texture_function[1] = 0;
    packet->texture_function_register = 0x14;
    packet->texture[0] = ((D_004280D4 << 20) | (base | ((D_004280A4 >> 6) << 14))) | 0xA8000000;
    packet->texture[1] = 2;
    packet->texture_register = 6;
    packet->wrap[0] = ((D_0042809C - 1) << 14) | 0xA;
    packet->wrap[1] = (D_004280A8 - 1) << 2;
    packet->wrap_register = 8;
    packet->depth_test = 0x30002;
    packet->depth_test_register = 0x47;
    packet->blend = 0x44;
    packet->blend_register = 0x42;
    packet->color[0] = (u32)scaled.x | ((u32)scaled.y << 8) | ((u32)scaled.z << 16) | ((u32)scaled.w << 24);
    packet->color[1] = 0x3F800000;
    packet->color_register = 1;
    packet->first_uv = 0x80008;
    packet->first_uv_register = 3;
    packet->first = ((0x800 - (D_00428094 >> 1)) << 4) | ((0x800 - (D_00428098 >> 1)) << 20);
    packet->first_register = 5;
    packet->second_uv = (((D_0042809C << 4) | 8) | (D_004280A8 << 20)) | 0x80000;
    packet->second_uv_register = 3;
    packet->second =
        ((((D_00428094 >> 1) + 0x7FF) << 4) | 0xA) | ((((D_00428098 >> 1) + 0x7FF) << 4 | 0xA) << 16);
    packet->second_register = 5;
    packet->last_test = 0x50002;
    packet->last_test_register = 0x47;
    packet->depth_buffer[0] = D_00428110 | (D_004280DC << 24);
    packet->depth_buffer[1] = 0;
    packet->depth_buffer_register = 0x4E;
    enqueue_dma_transfer(0, 1, 1, 1, (u32)packet & 0x0FFFFFFF, 0, 0, 0);
}
