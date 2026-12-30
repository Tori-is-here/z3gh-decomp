#include "m2c_prelude.h"
s32 create_ordered_resource_record_with_children();
s32 get_resource_header_entry();
s32 initialize_resource_descriptor();
M2C_UNK memset_00125858();
u8 *register_priority_ordered_record();
M2C_UNK set_descriptor_context_pointer();
extern M2C_UNK D_00420E08[];
extern s32 D_00428160;
extern s32 D_004D27CC[];
extern s32 D_004D27E0[];
extern M2C_UNK D_004D2806[];
extern void func_001F48C0();
extern void func_001F4A30();

void func_001F76A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s16 *flag;
    u8 *base;
    u8 *context;
    s32 resource;
    s32 header;
    s32 descriptor;
    u8 *node;
    u8 *data;
    flag = (s16 *)(((u8 *)D_004D2806) + arg0 * 16);
    if (*flag != 0) {
        return;
    }
    base = (u8 *)(D_00428160 + arg0 * 0x2030);
    context = base + 0x830;
    if (*((f32 *)(base + 0x874)) - *((f32 *)(*((u8 **)(base + 0x13E4)) + 0xC)) >
        5.0f + *((f32 *)(base + 0x2078))) {
        return;
    }
    resource = *D_004D27CC;
    arg1 = 6;
    if (arg3 & 4) {
        arg1 += 0x100;
    }
    header = get_resource_header_entry(resource, arg1 + (*D_004D27E0 << 7));
    descriptor = get_resource_header_entry(resource, 0x204);
    if (header != 0 && descriptor != 0) {
        node = register_priority_ordered_record(0x85000000, D_00420E08, 0, func_001F48C0, func_001F4A30);
        *((u32 *)(node + 0x20)) &= ~0x1800;
        *((u32 *)(node + 0x20)) |= 0x1800;
        memset_00125858(node + 0x30, 0, 0x80);
        data = node + 0x30;
        *((s32 *)(data + 8)) = get_resource_header_entry(resource, 0x280);
        *((s32 *)(data + 0xC)) = initialize_resource_descriptor(descriptor, 0);
        set_descriptor_context_pointer(*((s32 *)(data + 0xC)));
        *((s32 *)(data + 0x10)) =
            create_ordered_resource_record_with_children(header, 1 << arg0 | 0x02000008, 0);
        *((u8 **)(data + 4)) = context + 0xC0;
        *((s32 *)data) = arg3 & 2;
        *((s16 *)(((u8 *)D_004D2806) + arg0 * 16)) = 1;
    }
}
