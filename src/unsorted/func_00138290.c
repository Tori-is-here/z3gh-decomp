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
void func_00138290(void *position, f32 *color)
{
    s8 *packet = D_00427EA8;
    if (color == 0)
        color = D_003A6BE0;
    vu_multiply(packet, color, D_004346B0);
    packet[0] = (s8)((f32 *)packet)[0];
    packet[1] = (s8)((f32 *)packet)[1];
    packet[2] = (s8)((f32 *)packet)[2];
    packet[3] = (s8)((f32 *)packet)[3];
    *(f32 *)(packet + 4) = 1.0f;
    *(u64 *)(packet + 8) = 1;
    WRITE_VERTEX_AT(packet + 16, position)
    D_00427EA8 = packet + 32;
    D_00427F10 += 2;
    D_00427F14 += 2;
    D_00427F18 += 2;
}
