#include "m2c_prelude.h"
#include "vu_inline.h"
typedef union {u128 align;f32 value[4];} Vector;
typedef struct {u8 *owner_position;Vector *vector;u8 reserved08[0x18];s16 kind,argument;u8 reserved24[8];} Event;
typedef struct {Vector position;u8 *owner;s16 group,command;} ModeCommand;
extern f32 D_00409170[4];
extern u8 *D_00427A5C,*D_00427A64;
extern void *memset_00125858(void*,s32,u32);
extern void func_0020FA70(void*);
extern void func_0021A520(s32,void*);
extern void func_00260790(ModeCommand*);
extern void *func_0020D630(s32,s32,s32);
extern void *create_ordered_resource_record_with_children(void*,u32,s32);
extern f32 normalize_vector3_in_place(f32*);
extern void build_half_angle_quaternion(void*,const void*,const void*);
extern void func_0020BF40(void*,const void*);
void func_002563C0(u8 *arg)
{
    Event event;
    ModeCommand command;
    Vector initial;
    Vector direction;
    Vector up;
    Vector quat;
    s32 side;
    s16 flags;
    up.value[0] = D_00409170[0];
    up.value[1] = D_00409170[1];
    up.value[2] = D_00409170[2];
    up.value[3] = D_00409170[3];
    side = *((s32 *)(*((u8 **)(arg + 8)) + 0x1350));
    flags = *((s16 *)(D_00427A64 + 0x80));
    if (flags & 0x20) {
        memset_00125858(&event, 0, 0x2c);
        func_0020FA70(&initial);
        event.owner_position = arg + 0x20;
        event.argument = 0;
        event.vector = &initial;
        event.kind = 0x18;
        func_0021A520(1, &event);
        return;
    }
    if (!(flags & 0x40)) {
        void *source;
        *((s16 *)(D_00427A64 + 0x82)) = side;
        memset_00125858(&event, 0, 0x2c);
        func_0020FA70(&initial);
        event.vector = &initial;
        event.argument = 0;
        event.kind = 0x18;
        event.owner_position = D_00427A5C;
        func_0021A520(1, &event);
        {
            u8 *src;
            Vector *dst = &command.position;
            vu_copy(dst, D_00427A5C);
        }
        command.owner = *((u8 **)(arg + 8));
        command.group = 7;
        command.command = 0x1a;
        func_00260790(&command);
        source = func_0020D630(side, 7, 0x19);
        *((void **)(D_00427A64 + 0x7C)) =
            create_ordered_resource_record_with_children(source, (side) ? (0x04000020) : (0x04000010), 0);
        {
            Vector *dst = &direction;
            u8 *src = arg + 0x30;
            vu_copy(dst, src);
        }
        normalize_vector3_in_place(direction.value);
        build_half_angle_quaternion(&quat, &up, &direction);
        func_0020BF40(*((void **)(D_00427A64 + 0x7C)), &quat);
        *((s16 *)(D_00427A64 + 0x80)) |= 0x40;
    }
}
