#include "m2c_prelude.h"
extern u8 *D_00427EA8;
extern s32 D_00427F10, D_00427F14, D_00427F18;
#include "vu_inline.h"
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
void emit_transformed_render_vertex(void *position, f32 *color, f32 *coordinate)
{
    s8 *packet = (s8 *)D_00427EA8;
    s8 *destination;
    if (color == 0)
        color = D_003A6BE0;
    *(s16 *)(packet + 0) = (s32)(16.0f * coordinate[0]);
    *(s16 *)(packet + 2) = (s32)(16.0f * coordinate[1]);
    *(u64 *)(packet + 8) = 3;
    destination = packet + 16;
    vu_multiply(destination, color, D_004346B0);
    packet[16] = (s8)*(f32 *)(packet + 16);
    packet[17] = (s8)*(f32 *)(packet + 20);
    packet[18] = (s8)*(f32 *)(packet + 24);
    packet[19] = (s8)*(f32 *)(packet + 28);
    *(f32 *)(packet + 20) = 1.0f;
    *(u64 *)(packet + 24) = 1;
    WRITE_VERTEX_AT(packet + 32, position)
    D_00427EA8 = (u8 *)(packet + 48);
    D_00427F10 += 3;
    D_00427F14 += 3;
    D_00427F18 += 3;
}
