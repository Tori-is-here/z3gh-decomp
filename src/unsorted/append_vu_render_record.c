#include "m2c_prelude.h"
extern u8 *D_00427EA8;
extern s32 D_00427F10, D_00427F14, D_00427F18;
/* Project a point with the view parameters in vf20 and vf21 and store it as a
 * GS vertex (XYZ2 register data). */
#define WRITE_VERTEX(packet, offset, position) \
    { \
        u32 x, y, z; \
        asm volatile { \
            lqc2 vf1, 0(position); \
            lui z, 0; \
            ori z, z, 5; \
            sw z, offset + 8(packet); \
            vdiv Q, vf0w, vf1z; \
            vaddx.z vf1, vf0, vf0x; \
            sw zero, offset + 12(packet); \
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
            sw z, offset + 4(packet); \
            or x, x, y; \
            sw x, offset + 0(packet); \
        } \
    }
void append_vu_render_record(void *position, f32 *coordinate)
{
    u8 *packet = D_00427EA8;
    *(s16 *)(packet + 0) = (s32)(16.0f * coordinate[0]);
    *(s16 *)(packet + 2) = (s32)(16.0f * coordinate[1]);
    *(u64 *)(packet + 8) = 3;
    WRITE_VERTEX(packet, 16, position)
    D_00427EA8 = packet + 32;
    D_00427F10 += 2;
    D_00427F14 += 2;
    D_00427F18 += 2;
}
