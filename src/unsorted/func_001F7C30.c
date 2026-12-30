#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct { float x,y,z,w; } Vec4;
void func_0020C030(s32, void *, s32);
void func_0020C220(s32, void *, s32);
void build_half_angle_quaternion(void *, void *, void *);
s32 create_ordered_resource_record_with_children(s32, s32, s32);
s32 get_resource_header_entry(s32,s32);
void *memset_00125858(void *,s32,s32);
M2C_UNK normalize_vector3_in_place();
u8 *register_priority_ordered_record(u32,void *,s32,void (*)(),void (*)());
extern Vec4 D_00404400, D_00404410;
extern u8 D_00420E48[];
extern s32 D_004D27CC[],D_004D27E0[];
extern void func_001F4F40(),func_001F5080();

static inline void neg(Vec4 *p) {
 /* VU0 macro code */
 asm volatile {
 lqc2 vf1, 0(p)
 vsub.xyz vf1, vf0, vf1
 sqc2 vf1, 0(p)
 }
}
static inline void add(Vec4 *r, Vec4 *p) {
 /* VU0 macro code */
 asm volatile {
 lqc2 vf1, 0(p)
 lqc2 vf2, 0(r)
 vadd.xyz vf1, vf1, vf2
 sqc2 vf1, 0(p)
 }
}
static inline void copydir(Vec4 *dst, Vec4 *src) {
 /* VU0 macro code */
 asm volatile {
 lqc2 vf1, 0(src)
 sqc2 vf1, 0(dst)
 }
}
static inline void initq(Vec4 *p) {
 /* VU0 macro code */
 asm volatile {
 sqc2 vf0, 0(p)
 }
}
void func_001F7C30(s32 arg0, Vec4 *pos, Vec4 *dir, s32 flags)
{
    s32 res = *D_004D27CC;
    s32 id;
    s32 e;
    s32 rec;
    Vec4 a;
    Vec4 b;
    Vec4 v;
    Vec4 q;
    u8 *o;
    id = 8;
    if (flags & 4)
        id += 0x100;
    rec = 0;
    id += *D_004D27E0 << 7;
    e = get_resource_header_entry(res, id);
    if (e)
        rec = create_ordered_resource_record_with_children(e, 0x02000001, 0);
    if (rec) {
        func_0020C220(rec, pos, 0);
        a = D_00404400;
        b = D_00404410;
        copydir(&v, dir);
        neg(&v);
        v.y = 0.0f;
        normalize_vector3_in_place(&v);
        {
            u8 *p = (u8 *)(&v);
            vu_add(p, p, &a);
        }
        normalize_vector3_in_place(&v);
        initq(&q);
        build_half_angle_quaternion(&q, &b, &v);
        func_0020C030(rec, &q, 0);
        o = register_priority_ordered_record(0x85000000, D_00420E48, 0, func_001F4F40, func_001F5080);
        *((s32 *)(o + 0x20)) &= ~0x800;
        *((s32 *)(o + 0x20)) |= 0x800;
        memset_00125858(o + 0x30, 0, 0x80);
        *((s32 *)(o + 0x38)) = rec;
        {
            s32 *p = (s32 *)(o + 0x30);
            p[1] = get_resource_header_entry(res, 0x280);
            p[0] = flags & 2;
        }
    }
}
