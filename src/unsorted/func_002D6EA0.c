#include "m2c_prelude.h"
M2C_UNK func_001F89A0();
u8 *get_context_record_by_index();
s32 get_resource_header_entry();
M2C_UNK memset_00125858();
u8 *register_priority_ordered_record();
extern u8 D_00403CD0[];
extern u8 D_004269E0[];
extern s32 g_scene_resource_context_clear_target[], D_004D27CC[], D_004D27E0[];
extern void func_002D6DC0();
extern void func_002D6C00();

void func_002D6EA0(void)
{
    s32 resource;
    u8 *context;
    u8 *record;
    u8 *entries;
    s32 index;
    u32 group;
    s32 *entry;
    u8 *data;
    resource = *D_004D27CC;
    context = get_context_record_by_index(0, 1);
    *((s16 *)(*((u8 **)(context + 0x10)) + 0xE)) = 2;
    *(*((s32 **)(context + 0x10))) = get_resource_header_entry(resource, 0x27F);
    func_001F89A0(context);
    record = register_priority_ordered_record(0x84000000, D_004269E0, context, func_002D6DC0, func_002D6C00);
    *((s32 *)(record + 0x20)) &= ~0x100;
    *((s32 *)(record + 0x20)) |= 0x100;
    memset_00125858(record + 0x30, 0, 0x80);
    entries = *((u8 **)(D_00403CD0 + *g_scene_resource_context_clear_target * 0x5C + (*D_004D27E0 << 5)));
    if (entries != 0) {
        index = 0;
        if (*((s32 *)entries) >= 0) {
            do {
                entry = (s32 *)(entries + index * 0x10);
                group = *entry - 100;
                if (*entry - 100 >= 0) {
                    if (get_context_record_by_index(0, group) != context) {
                        goto group_dispatch;
                    }
                    data = record + 0x30;
                    memset_00125858(data, 0, 0x80);
                    *((s32 **)data) = entry;
                    memset_00125858(data + 0x10, 0, 0x10);
                    memset_00125858(data + 0x20, 0, 0x10);
                    goto group_dispatch;
                resume_group:
                    for (; group == (*entry - 100 & 0xFFFFFFFF); index++) {
                        entry += 4;
                    }

                } else {
                    index++;
                }
            } while (*((s32 *)(entries + index * 0x10)) >= 0);
        }
    }
    return;
group_dispatch:
    goto resume_group;
}
