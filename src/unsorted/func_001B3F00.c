#include "m2c_prelude.h"
s32 func_001E27B0();
u8 *create_character_resource_context(s32,s32,s32,s32,s32);
s32 queue_file_read_by_id();
M2C_UNK release_unselected_character_render_contexts();
M2C_UNK release_unselected_character_slot_requests();
M2C_UNK reset_character_animation_action_state();
M2C_UNK reset_character_meta_control_state();
void func_001B3F00(u8 *arg0)
{
    s8 *base;
    s16 state;
    s32 slot;
    s32 offset;
    s32 selected;
    u8 **resource;
    u8 *entry;
    u8 *created;
    u8 *request;
    u8 *data;
    *((s16 *)(arg0 + 0xCAE)) = *((s16 *)(arg0 + 0xCAC));
    *((s16 *)(arg0 + 0xCAC)) = 0x32;
    if (*((s16 *)(arg0 + 0xCAE)) == *((s16 *)(arg0 + 0xCAC))) {
        *((s16 *)(arg0 + 0xCB0)) = *((s16 *)(arg0 + 0xCB0)) + 1;
    } else {
        *((s16 *)(arg0 + 0xCB0)) = 0;
    }
    state = (((s16 *)arg0) + 0x5)[1617];
    base = arg0;
    switch (state) {
    case 0:
        *((u16 *)(base + 0xCB2)) = 1U;
        break;

    case 1:
        *((u16 *)(arg0 + 0xCB2)) = 2U;
        break;

    case 4:
        *((u16 *)(base + 0xCB2)) = 4U;
        break;

    case 5:
        *((u16 *)(base + 0xCB2)) = 8U;
        break;

    case 6:
        *((u16 *)(base + 0xCB2)) = 16U;
        break;

    case 7:

    case 8:
        *((u16 *)(arg0 + 0xCB2)) = 32U;
        break;

    case 9:
        *((u16 *)(base + 0xCB2)) = 64U;
        break;

    case 11:
        *((u16 *)(base + 0xCB2)) = 128U;
        break;

    default:
        *((u16 *)(arg0 + 0xCB2)) = 0U;
        break;
    }

    if (*(base + 0x2010) != 0) {
        *((u16 *)(base + 0xCB2)) = *((u16 *)(arg0 + 0xCB2)) | 0x8000;
    }
    if (*(base + 0x2011) != 0) {
        *((u16 *)(base + 0xCB2)) = *((u16 *)(base + 0xCB2)) | 0x4000;
    }
    if (*((s32 *)(base + 0xBA4)) == *((s32 *)(base + 0xBA8))) {
        *((s32 *)(base + 0xBA8)) = func_001E27B0(arg0);
    }
    selected = *((s32 *)(base + 0xBA8));
    release_unselected_character_render_contexts(arg0, selected);
    release_unselected_character_slot_requests(arg0, selected);
    slot = *((s32 *)(base + 0xBA8));
    offset = slot * 4;
    resource = (u8 **)(offset + ((s32)arg0) + 0x1DB8);
    if (!(*resource)) {
        entry = *((u8 **)(arg0 + 0x1CF8)) + slot * 20;
        created = create_character_resource_context(*((s16 *)(entry + 0xD6)), *((s16 *)(entry + 0xD8)),
                                                    *(((s8 *)(slot + ((s32)arg0))) + 0x1D0C),
                                                    *((s32 *)(arg0 + 0x1350)), 0);
        if (created) {
            *((s32 *)(arg0 + 0x1EF8)) = *((s32 *)(created + 0x20));
            *resource = created;
        }
    }
    request = arg0 + slot * 28 + 0x1DF8;
    data = request;
    if (!(*((s32 *)(request + 0x18))) && !(*((s32 *)request)) && !(*((s32 *)(data + 0x14)))) {
        selected = *((s32 *)(*((u8 **)(arg0 + 0x1CF8)) + offset));
        if (selected != -1) {
            selected = queue_file_read_by_id(selected, 0, 1);
            *((s32 *)(request + 0x14)) = selected;
            *((s32 *)(base + 0x1EF8)) = selected;
        }
    }
    data = *((u8 **)(base + 0x17A0));
    if (*((s16 *)(data + 0x1A)) > 0) {
        *((s32 *)(base + 0xB70)) = ((s16 *)(data + 0x18))[*(base + 0x1FF9) != 0];
    } else {
        *((s32 *)(base + 0xB70)) = *((s16 *)(data + 0x18));
    }
    *((s32 *)(base + 0xB70)) = *((s32 *)(base + 0xB70)) + *((s32 *)(base + 0xBA8));
    *((s16 *)(base + 0x1A58)) = *((s16 *)(*((u8 **)(base + 0x17A0)) + 0x10));
    *((s16 *)(base + 0x1A5A)) = 0;
    *((s16 *)(base + 0x1A5C)) = 0;
    reset_character_animation_action_state(arg0);
    state = *((s16 *)(base + 0xCAE));
    if (state == 5 || state == 9) {
        *((s32 *)(base + 0x1770)) = 0;
    }
    *((s32 *)(base + 0xCB8)) = 0;
    *(base + 0x2003) = 0;
    *(base + 0x1FFD) = 0;
    *((s16 *)(base + 0x1820)) = 0;
    *(base + 0x2004) = 0;
    *((s16 *)(base + 0xCB4)) = 0;
    *(base + 0x2020) = 0;
    reset_character_meta_control_state(arg0);
}
