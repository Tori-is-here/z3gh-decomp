#include "m2c_prelude.h"
#include "vector_math.h"
#include "vu_inline.h"

void func_0020F4D0(void *out, void *actor_record, s32 joint, f32 scale)
{
    union {
        u128 aligned;
        f32 lane[4];
    } delta;
    {
        f32 *destination = delta.lane;
        u8 *origin = (u8 *)(((u32)actor_record) + 0x650u);
        u8 *target = *((u8 **)(((u8 *)actor_record) + 0x1354)) + 0x650;
        vu_subtract(destination, target, origin);
    }
    scale_normalize_xyz_copy_and_return_length(delta.lane, delta.lane, scale);
    switch (joint) {
    case 24: {
        u8 *second = (u8 *)(((u32)actor_record) + 0x6e0u);
        f32 fraction = 0.5f;
        u8 *first = (u8 *)(((u32)actor_record) + 0x6d0u);
        u32 fraction_bits;
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(first)
            mfc1 fraction_bits, fraction
            nop
            qmtc2 fraction_bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz ACC, vf1, vf0
            vmaddx.xyz vf1, vf2, vf3
            sqc2 vf1, 0(out)
        }
        break;
    }

    case 23: {
        u8 *second = (u8 *)(((u32)actor_record) + 0x740u);
        f32 fraction = 0.5f;
        u8 *first = (u8 *)(((u32)actor_record) + 0x730u);
        u32 fraction_bits;
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(first)
            mfc1 fraction_bits, fraction
            nop
            qmtc2 fraction_bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz ACC, vf1, vf0
            vmaddx.xyz vf1, vf2, vf3
            sqc2 vf1, 0(out)
        }
        break;
    }

    case 25: {
        u8 *second = (u8 *)(((u32)actor_record) + 0x720u);
        f32 fraction = 0.5f;
        u8 *first = (u8 *)(((u32)actor_record) + 0x710u);
        u32 fraction_bits;
        asm volatile {
            lqc2 vf1, 0(second)
            lqc2 vf2, 0(first)
            mfc1 fraction_bits, fraction
            nop
            qmtc2 fraction_bits, vf3
            vsub.xyz vf2, vf2, vf1
            vaddax.xyz ACC, vf1, vf0
            vmaddx.xyz vf1, vf2, vf3
            sqc2 vf1, 0(out)
        }
        break;
    }

    default: {
        u8 *source = (u8 *)(((u32)actor_record) + (joint << 4) + 0x650u);
        vu_copy(out, source);
        break;
    }
    }

    {
        f32 *shift = delta.lane;
        vu_add(out, out, shift);
    }
}
