#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Event { f32 position[4]; u8 unknown_10[0x10]; s32 side; u8 unknown_24[8]; u32 flags; s16 unknown_30; s16 kind; u8 unknown_34[12]; } Event;
typedef struct Slot { u8 unknown_00[0x2C]; u32 flags; u8 unknown_30[0x20]; f32 rotation[4]; f32 position[4]; u8 unknown_70[8]; s32 joint; f32 timer; } Slot;
extern Slot *D_00427A54;
extern u8 *D_00427A5C;
extern u8 *g_render_data_base;
extern s8 D_00428074;
extern s32 find_motion_factory_entry(void *, const char *);
extern s32 push_vu_register_state(const void *);
extern s32 pop_vu_register_states(u32);
extern void rotate_loaded_vu_matrix_about_y(s32);
extern void motion_matrix_to_quaternion(void *, const void *);
extern void *memset(void *, s32, u32);
extern void func_00245470(Event *);
extern const char D_004222C8[];
static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return *(f32 *)(g_render_data_base + 0x8930);
    return (D_00428074 != 3) ? 1.0f : 1.2f;
}
static inline s32 is_stopped(void)
{
    if (g_render_data_base != 0)
        return *(s16 *)(g_render_data_base + 0x8984);
    return 0;
}
void func_002450C0(s32 side)
{
    Event event;
    Slot *slot = &D_00427A54[side];
    u8 *character = g_render_data_base + side * 0x2030 + 0x830;

    if (is_stopped() && *(s16 *)(D_00427A5C + 0x91A) == 0)
        return;
    if (*(f32 *)(character + 0x17C0) <= 0.0f)
        return;
    if (slot->flags & 1)
        return;
    slot->timer += frame_step();
    if (slot->timer < 10.0f * frame_step())
        return;
    if (*(u8 **)(character + 0xB88) != 0)
        slot->joint = find_motion_factory_entry(*(void **)(*(u8 **)(character + 0xB88) + 4), D_004222C8);
    else
        slot->joint = 0x18;
    push_vu_register_state(0);
    vu_load_transform(*(u8 **)(*(u8 **)(character + 0xB88) + 0x408) + slot->joint * 0x40);
    rotate_loaded_vu_matrix_about_y(*(s32 *)(character + 0x17A4));
    motion_matrix_to_quaternion(slot->rotation, 0);
    vu_store_position(slot->position);
    vu_add(slot->position, slot->position, character + 0x40);
    pop_vu_register_states(1);
    memset(&event, 0, sizeof(event));
    vu_copy(event.position, slot->position);
    event.kind = 0x10;
    event.flags = 0x800;
    event.side = side;
    event.unknown_30 = 0;
    func_00245470(&event);
    slot->timer = 0.0f;
}
