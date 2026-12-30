#include "m2c_prelude.h"
extern u8 *D_00427EA8;
extern s32 D_00427F10, D_00427F14, D_00427F18;
/* Project a point with the view parameters in vf20 and vf21 and store it as a
 * GS vertex (XYZ2 register data). */
static inline void write_vertex(u8 *packet, void *position)
{
    u32 x, y, z;
    asm volatile {
        lqc2 vf1, 0(position)
        lui z, 0
        ori z, z, 5
        sw z, 8(packet)
        vdiv Q, vf0w, vf1z
        vaddx.z vf1, vf0, vf0x
        sw zero, 12(packet)
        vmulaw.xyzw acc, vf21, vf0w
        vmadd.xyzw vf1, vf20, vf1
        vwaitq
        vmaddq.z vf1, vf20, Q
        vmaxw.z vf1, vf1, vf20w
        vminiw.z vf1, vf1, vf21w
        vaddy.x vf2, vf0, vf1y
        vaddz.x vf3, vf0, vf1z
        vftoi0.xyzw vf1, vf1
        vftoi0.xyzw vf2, vf2
        vftoi0.xyzw vf3, vf3
        qmfc2 x, vf1
        qmfc2 y, vf2
        qmfc2 z, vf3
        andi x, x, 0xFFFF
        andi y, y, 0xFFFF
        sll y, y, 16
        sw z, 4(packet)
        or x, x, y
        sw x, 0(packet)
    }
}
void func_00138610(void *position)
{
    u8 *packet = D_00427EA8;
    write_vertex(packet, position);
    D_00427EA8 = packet + 16;
    D_00427F10 += 1;
    D_00427F14 += 1;
    D_00427F18 += 1;
}
