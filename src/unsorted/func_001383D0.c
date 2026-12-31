#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *D_00427EA8;
extern s32 D_00427F10, D_00427F14, D_00427F18;
extern f32 D_003A6BE0[4], D_004346B0[4];
/* Project a point with the view parameters in vf20 and vf21 and store it as a
 * GS vertex (XYZ2 register data). */
#define WRITE_VERTEX_AT(address, position) \
    { \
        u32 x, y, z; \
        s8 *vertex = address; \
        asm volatile { \
            lqc2 vf1, 0(position); \
            lui z, 0; \
            ori z, z, 5; \
            sw z, 8(vertex); \
            vdiv Q, vf0w, vf1z; \
            vaddx.z vf1, vf0, vf0x; \
            sw zero, 12(vertex); \
            vmulaw.xyzw acc, vf21, vf0w; \
            vmadd.xyzw vf1, vf20, vf1; \
            vwaitq; \
            vmaddq.z vf1, vf20, Q; \
            vmaxw.z vf1, vf1, vf20w; \
            vminiw.z vf1, vf1, vf21w; \
            vaddy.x vf2, vf0, vf1y; \
            vaddz.x vf3, vf0, vf1z; \
            vftoi0.xyzw vf1, vf1; \
            vftoi0.xyzw vf2, vf2; \
            vftoi0.xyzw vf3, vf3; \
            qmfc2 x, vf1; \
            qmfc2 y, vf2; \
            qmfc2 z, vf3; \
            andi x, x, 0xFFFF; \
            andi y, y, 0xFFFF; \
            sll y, y, 16; \
            sw z, 4(vertex); \
            or x, x, y; \
            sw x, 0(vertex); \
        } \
    }
void func_001383D0(void *position0, f32 *color0, void *position1, f32 *color1)
{
    s8 *packet = (s8 *)D_00427EA8;
    s8 *second;

    if (color0 == 0)
        color0 = D_003A6BE0;
    if (color1 == 0)
        color1 = D_003A6BE0;
    vu_multiply(packet, color0, D_004346B0);
    packet[0] = (s8)*(f32 *)(packet + 0);
    packet[1] = (s8)*(f32 *)(packet + 4);
    packet[2] = (s8)*(f32 *)(packet + 8);
    packet[3] = (s8)*(f32 *)(packet + 12);
    *(f32 *)(packet + 4) = 1.0f;
    *(u64 *)(packet + 8) = 1;
    WRITE_VERTEX_AT(packet + 16, position0)
    second = packet + 32;
    vu_multiply(second, color1, D_004346B0);
    packet[32] = (s8)*(f32 *)(packet + 32);
    packet[33] = (s8)*(f32 *)(packet + 36);
    packet[34] = (s8)*(f32 *)(packet + 40);
    packet[35] = (s8)*(f32 *)(packet + 44);
    *(f32 *)(packet + 36) = 1.0f;
    *(u64 *)(packet + 40) = 1;
    WRITE_VERTEX_AT(packet + 48, position1)
    D_00427EA8 = (u8 *)packet + 64;
    D_00427F10 += 4;
    D_00427F14 += 4;
    D_00427F18 += 4;
}
