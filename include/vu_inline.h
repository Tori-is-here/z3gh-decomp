#ifndef DBZ_VU_INLINE_H
#define DBZ_VU_INLINE_H

/* Four-float vectors on VU0. The game uses these inline all over; written as
 * inline functions they give the original instruction order. The current
 * transform is kept in vf28-vf31, with a second one in vf24-vf27. */

static inline void vu_copy(void *dst, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_clear(void *dst)
{
    asm volatile {
        sqc2 vf0, 0(dst)
    }
}

static inline void vu_add(void *dst, void *a, void *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_subtract(void *dst, void *a, void *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_multiply(void *dst, void *a, void *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vmul.xyzw vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_negate(void *dst, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vsub.xyz vf1, vf0, vf1
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_cross(void *dst, void *a, void *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vopmula.xyz ACC, vf1, vf2
        vopmsub.xyz vf1, vf2, vf1
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_translate(void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf31, vf31, vf0w
    }
}

/* Adds one number to each part of the vector in memory. */
static inline void vu_offset(void *vector, float x, float y, float z, float w)
{
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;

    asm volatile {
        mfc1 a, x
        mfc1 b, y
        mfc1 c, z
        mfc1 d, w
        lqc2 vf5, 0(vector)
        qmtc2 a, vf1
        qmtc2 b, vf2
        qmtc2 c, vf3
        qmtc2 d, vf4
        vaddx.x vf5, vf5, vf1x
        vaddx.y vf5, vf5, vf2x
        vaddx.z vf5, vf5, vf3x
        vaddx.w vf5, vf5, vf4x
        sqc2 vf5, 0(vector)
    }
}

static inline void vu_transform_point(void *dst, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_transform_direction(void *dst, void *a)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_load_transform(void *a)
{
    asm volatile {
        lqc2 vf28, 0(a)
        lqc2 vf29, 0x10(a)
        lqc2 vf30, 0x20(a)
        lqc2 vf31, 0x30(a)
    }
}

static inline void vu_store_transform(void *dst)
{
    asm volatile {
        sqc2 vf28, 0(dst)
        sqc2 vf29, 0x10(dst)
        sqc2 vf30, 0x20(dst)
        sqc2 vf31, 0x30(dst)
    }
}

static inline void vu_restore_transform(void)
{
    asm volatile {
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
    }
}

static inline void vu_load_position(void *a)
{
    asm volatile {
        lqc2 vf31, 0(a)
    }
}

static inline void vu_store_position(void *dst)
{
    asm volatile {
        sqc2 vf31, 0(dst)
    }
}

#endif
