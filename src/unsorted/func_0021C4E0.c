#include "m2c_prelude.h"
#include "vu_inline.h"

void func_0020C030(s32, void *, s32);
u8 *func_00217720(s32, s32);
s32 *func_00248190(s32);
void build_half_angle_quaternion(void *, void *, s32);
s32 create_ordered_resource_record_with_children(s32, s32, s32);
void memset_00125858(void *, s32, s32);
void normalize_vector3_in_place(s32);
extern f32 D_00408550[4];
typedef struct { s32 f[4]; } __attribute__((aligned(16))) Q4;
extern void func_00214940();
extern void func_00214B00();

void func_0021C4E0(u8 *arg0)
{
    s128 sp70;
    s128 sp60;
    u8 *s3;
    u8 *s2;
    u8 *s1;
    s32 *v;
    s32 s0;
    s3 = func_00217720(-1, 0x10);
    if (s3 != NULL) {
        s2 = *((u8 **)(arg0 + 8));
        ((f32 *)(&sp70))[0] = D_00408550[0];
        ((f32 *)(&sp70))[1] = D_00408550[1];
        ((f32 *)(&sp70))[2] = D_00408550[2];
        ((f32 *)(&sp70))[3] = D_00408550[3];
        if (s3 != 0) {
            *((void **)(s3 + 8)) = func_00214940;
            *((void **)(s3 + 0xC)) = func_00214B00;
            s1 = s3 + 0x20;
            memset_00125858(s1, 0, 0x50);
            s0 = *((s16 *)(arg0 + 0x16));
            v = func_00248190(*((s32 *)(s2 + 0x1350)));
            *((s32 *)(s3 + 0x10)) =
                create_ordered_resource_record_with_children(v[v[2] + s0 + 5], 0x04000002, 0);
            if (*((s32 *)(s3 + 0x10)) != 0) {
                vu_copy(s1, *((u8 **)arg0));
                normalize_vector3_in_place(*((s32 *)(arg0 + 4)));
                build_half_angle_quaternion(&sp60, &sp70, *((s32 *)(arg0 + 4)));
                func_0020C030(*((s32 *)(s3 + 0x10)), &sp60, 0);
                s0 = *((s16 *)(arg0 + 0x14));
                v = func_00248190(*((s32 *)(s2 + 0x1350)));
                *((s32 *)(s1 + 0x20)) = v[v[2] + s0 + 5];
                *((s32 *)(s1 + 0x28)) =
                    *((s32 *)(s2 + 0x1350)) * 0x600 + 0x03004000 + *((s16 *)(arg0 + 0x14)) * 0x30;
            }
        }
    }
}
