#include "m2c_prelude.h"

extern s32 *func_00217720(s32, s64);
extern s32 func_0020D630(s32, s32, s32);
extern s32 func_0020D360(s32, s32, s32);
typedef struct OrderedResourceRecord OrderedResourceRecord;
typedef struct OrderedResourceDescriptorRoot OrderedResourceDescriptorRoot;
extern OrderedResourceRecord *create_ordered_resource_record_with_children(OrderedResourceDescriptorRoot *, u32, s32);
extern void *memset_00125858(void *, s32, u32);
extern void transform_atr_effect_reference_vector(s32, s32, u8 *, s32);
extern f32 normalize_vector3_in_place(f32 [4]);
extern void build_half_angle_quaternion(f32 [4], const f32 [4], const f32 [4]);
extern void func_0020C030(OrderedResourceRecord *, const f32 *, s32);
extern void func_00214940(void *);
extern void func_00214B00(void *);
extern float D_0040F640[4], D_0040F650[4];

typedef union { s128 alignment; f32 lanes[4]; } AtrEffectVector;

void func_002CF180(u8 *arg0, s32 arg1, s32 arg2)
{
    AtrEffectVector pos, end, quat, axis;
    s32 id;
    u8 *obj;
    u8 *data;
    s32 res;
    u32 flags;
    id = *(s32 *)(arg0 + 0x1350);
    obj = (u8 *)func_00217720((s16)id, 2);
    if (obj != 0) {
        *(void (**)(void *))(obj + 8) = func_00214940;
        *(void (**)(void *))(obj + 12) = func_00214B00;
        data = obj + 0x20;
        memset_00125858(data, 0, 0x50);
        res = func_0020D630(id, 1, arg2);
        if (res != 0) {
            if (id != 0) flags = 0x04000008;
            else flags = 0x04000004;
            *(OrderedResourceRecord **)(obj + 0x10) = create_ordered_resource_record_with_children((OrderedResourceDescriptorRoot *)(u32)res, flags, 0);
        }
        if (*(OrderedResourceRecord **)(obj + 0x10) != 0) {
            transform_atr_effect_reference_vector((s32)(u32)pos.lanes, (s32)(u32)D_0040F640, arg0, 15);
            transform_atr_effect_reference_vector((s32)(u32)end.lanes, (s32)(u32)D_0040F650, arg0, 15);
            {
                u8 *src = (u8 *)pos.lanes;
                u8 *dst = data;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(src)
                    sqc2 vf1, 0(dst)
                }
            }
            {
                u8 *dst = (u8 *)pos.lanes;
                u8 *src = (u8 *)end.lanes;
                u8 *src2 = (u8 *)pos.lanes;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(src)
                    lqc2 vf2, 0(src2)
                    vsub.xyz vf1, vf1, vf2
                    sqc2 vf1, 0(dst)
                }
            }
            normalize_vector3_in_place(pos.lanes);
            axis.lanes[0] = 0.0f;
            axis.lanes[1] = 1.0f;
            axis.lanes[2] = 0.0f;
            axis.lanes[3] = 1.0f;
            build_half_angle_quaternion(quat.lanes, axis.lanes, pos.lanes);
            func_0020C030(*(OrderedResourceRecord **)(obj + 0x10), quat.lanes, 0);
            *(s32 *)(data + 0x20) = func_0020D630(id, 1, arg1);
            *(s32 *)(data + 0x28) = func_0020D360(id, 1, arg1);
        }
    }
}
