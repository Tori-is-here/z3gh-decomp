#include "m2c_prelude.h"
#include "vu_inline.h"
void multiply_quaternion_xyzw(f32 *, const f32 *, const f32 *);
void func_0020C030(u8 *arg0, u8 *arg1, s32 arg2)
{
    u8 *node;
    u8 *obj;
    u8 *descriptor;
    u8 *first;
    u8 *item;
    u8 *end;
    u8 *dst = arg0 + 0x20;
    vu_copy(dst, arg1);
    node = *((u8 **)(arg0 + 0x30));
    while (node != 0) {
        obj = *((u8 **)(node + 8));
        if (*((s32 *)(obj + 8)) & 0x2000 &&
            !(*((s32 *)((descriptor = *((u8 **)(obj + 0x14))) + 8)) & 0x08000000)) {
            first = *((u8 **)(obj + 0x20));
            if (first != 0) {
                if (arg2) {
                    multiply_quaternion_xyzw((f32 *)(first + 0x30), (const f32 *)(descriptor + 0x40),
                                             (const f32 *)arg1);
                } else {
                    dst = first + 0x30;
                    vu_copy(dst, arg1);
                }
            }
            if (*((s32 *)(obj + 0x4C))) {
                item = *((u8 **)(obj + 0x3C));
                end = obj + 0x44;
                while (item != end) {
                    if (arg2) {
                        multiply_quaternion_xyzw((f32 *)(item + 0x30),
                                                 (const f32 *)(*((u8 **)(obj + 0x14)) + 0x40),
                                                 (const f32 *)arg1);
                    } else {
                        dst = item + 0x30;
                        vu_copy(dst, arg1);
                    }
                    item = *((u8 **)item);
                }
            }
        }
        node = *((u8 **)node);
    }
}
