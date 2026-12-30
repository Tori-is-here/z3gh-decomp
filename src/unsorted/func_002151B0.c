#include "m2c_prelude.h"
#include "vu_inline.h"
s32 func_0020D360();
s32 func_0020D490();
s32 func_0020D630();
M2C_UNK func_00211BC0();
u8 *func_00217720(s64, s16);
s32 create_ordered_resource_record_with_children();
M2C_UNK memset_00125858();
M2C_UNK save_vu_matrix_and_load_optional();
M2C_UNK write_motion_matrix_from_quaternion();
extern s8 D_00428074;
extern u8 *D_00428160;
extern u8 D_0051E750[];
extern void func_00213AF0();
extern void func_00214050();
extern void func_00214AB0();
static inline f32 frame_step(void) { if (D_00428160 != 0) { return *(f32 *) ((u8 *) D_00428160 + 0x8930); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
void func_002151B0(u8 *arg0)
{
    unsigned long long owner;
    s32 owner2;
    u8 *obj;
    u8 *body;
    unsigned long long kind;
    s64 key;
    s32 resource;
    s64 flags;
    f32 scale;
    u8 *base;
    owner = *((s32 *)(*((u8 **)(arg0 + 0x6C)) + 0x1350));
    obj = func_00217720((s16)owner, *((s16 *)(arg0 + 0x50)));
    if (obj) {
        *((void **)(obj + 8)) = func_00213AF0;
        *((s32 *)(obj + 0xC)) = 0;
        if (*((f32 *)(arg0 + 0x84))) {
            *((f32 *)(obj + 0x18)) = *((f32 *)(arg0 + 0x84));
        } else {
            *((f32 *)(obj + 0x18)) = 100.0f;
        }
        body = obj + 0x20;
        memset_00125858(body, 0, 0x50);
        vu_copy(body, arg0);
        vu_copy(body + 0x10, arg0 + 0x30);
        scale = frame_step();
        flags = (s16)owner;
        *((f32 *)(body + 0x30)) = *((f32 *)(arg0 + 0x80)) * scale;
        *((s16 *)(body + 0x46)) = *((s16 *)(arg0 + 0x90));
        *((s16 *)(body + 0x48)) = *((s16 *)(arg0 + 0x5A));
        *((s16 *)(body + 0x4A)) = *((s16 *)(arg0 + 0x5C));
        obj = func_00217720(flags, *((s16 *)(arg0 + 0x50)));
        if (obj) {
            *((void **)(obj + 8)) = func_00214050;
            *((void **)(obj + 0xC)) = func_00214AB0;
            body = obj + 0x20;
            *((f32 *)(obj + 0x18)) = *((f32 *)(arg0 + 0x84));
            memset_00125858(body, 0, 0x50);
            kind = *((s16 *)(arg0 + 0x50));
            owner2 = *((s32 *)(*((u8 **)(arg0 + 0x6C)) + 0x1350));
            resource = func_0020D630(owner2, *((s16 *)(arg0 + 0x96)), *((s16 *)(arg0 + 0xA2)));
            if (resource) {
                key = ((s64)(kind << 48)) >> 48;
                switch (key) {
                case 1:
                    if (owner2) {
                        flags = 0x04000020;
                    } else {
                        flags = 0x04000010;
                    }
                    break;

                case 2:
                    if (owner2) {
                        flags = 0x04000008;
                    } else {
                        flags = 0x04000004;
                    }
                    break;

                case 4:
                    if (owner2) {
                        flags = 0x400020;
                    } else {
                        flags = 0x400010;
                    }
                    break;

                case 8:
                    flags = 0x400008;
                    break;

                case 0x10:
                    flags = 0x04000002;
                    break;

                case 0x400:
                    flags = 0x04000040;
                    break;

                case 0x800:
                    if (owner2) {
                        flags = 0x04000100;
                    } else {
                        flags = 0x04000080;
                    }
                    break;

                default:
                    flags = 0;
                    break;
                }

                *((s32 *)(obj + 0x10)) = create_ordered_resource_record_with_children(resource, flags, 0);
            }
            owner2 = *((s32 *)(*((u8 **)(arg0 + 0x6C)) + 0x1350));
            *((s32 *)(body + 0x20)) = func_0020D630(owner2, *((s16 *)(arg0 + 0x94)), *((s16 *)(arg0 + 0xA0)));
            *((s32 *)(body + 0x28)) = func_0020D360(owner2, *((s16 *)(arg0 + 0x94)), *((s16 *)(arg0 + 0xA0)));
            resource = *((s16 *)(arg0 + 0xA4));
            if (resource > 0) {
                *((s32 *)(body + 0x24)) = func_0020D490(owner2, *((s16 *)(arg0 + 0x98)), resource);
            } else {
                *((s32 *)(body + 0x24)) = 0;
            }
            if (*((s32 *)(obj + 0x10))) {
                base = D_0051E750 + *((s16 *)(arg0 + 0x90)) * 0x2140;
                func_00211BC0(*((s16 *)(arg0 + 0x90)));
                obj = D_0051E750 + *((s16 *)(arg0 + 0x90)) * 0x2140 + 0x40;
                save_vu_matrix_and_load_optional(obj);
                vu_load_position(arg0);
                vu_store_transform(obj);
                vu_restore_transform();
                write_motion_matrix_from_quaternion(base + 0x40, arg0 + 0x40, arg0);
                *((s16 *)(body + 0x46)) = *((s16 *)(arg0 + 0x90));
                *((s16 *)(body + 0x48)) = *((s16 *)(arg0 + 0x5A));
                *((s16 *)(body + 0x4A)) = *((s16 *)(arg0 + 0x5C));
                *((s32 *)(body + 0x34)) = *((s32 *)(arg0 + 0x70));
                *((s16 *)(body + 0x44)) = *((s32 *)(arg0 + 0x68));
            }
        }
    }
}
