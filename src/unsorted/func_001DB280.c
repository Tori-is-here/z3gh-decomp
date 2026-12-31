#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Slot {
    f32 position[4]; f32 direction[4]; f32 target_position[4]; f32 normal[4];
    struct Task *task; f32 distance; s16 time; u8 unknown_4A[2]; s8 target; s8 kind; u8 unknown_4E; s8 side;
} Slot;
typedef struct Task { u8 unknown_00[0x30]; Slot *slot; } Task;
typedef struct Actor {
    u8 unknown_0000[0x150]; Slot slots[16]; u8 unknown_0650[0x10]; f32 center[4]; u8 unknown_0670[0xC0]; f32 hand[4];
    u8 unknown_0740[0xC14]; struct Actor *opponent; u8 unknown_1358[0x44C]; s32 yaw; u8 unknown_17A8[0x888];
} Actor;
typedef struct Data { u8 unknown_0000[0x830]; Actor actors[4]; u8 unknown_88F0[0x48]; s32 mode; } Data;
typedef struct Event { void *source; f32 *direction; Actor *actor; Slot *slot; s32 unknown_10[4]; } Event;
extern Data *g_render_data_base;
extern char D_00420B10[];
extern u8 g_mode_vu_render_state_context_003A7000[];
extern Slot *allocate_character_shot_control_slot(Actor *);
extern Task *register_tcb(void *, s32, s32, s32, s32, void *);
extern void func_001D7B50();
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern f32 normalize_xyz_copy_and_return_length(void *, const void *);
extern void func_0021D270(s32, Event *);
static inline void rotate(void *out, void *vector)
{
    asm volatile {
        lqc2 vf1, 0(vector)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(out)
    }
}
static inline void get_forward(void *out, Actor *actor)
{
    f32 forward[4] = {0.0f, 0.0f, 3.8f, 1.0f};

    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    rotate_loaded_vu_matrix_pair_about_y(actor->yaw);
    rotate(out, forward);
    pop_vu_register_states(1);
}
static inline void notify(Slot *slot, s32 side)
{
    Event event;

    event.actor = &g_render_data_base->actors[slot->side];
    event.slot = slot;
    func_0021D270(0, &event);
    if (side != 0) {
        f32 normal[4];

        normalize_xyz_copy_and_return_length(normal, slot->direction);
        event.source = slot;
        event.direction = normal;
        event.actor = &g_render_data_base->actors[slot->side];
        func_0021D270(5, &event);
    }
}
void func_001DB280(Actor *actor, s32 amount, s8 kind, s32 side, void *position, void *direction)
{
    Slot *slot;

    if ((g_render_data_base->mode == 4 || g_render_data_base->mode == 5 || g_render_data_base->mode == 8) && amount > 0) {
        slot = allocate_character_shot_control_slot(actor);
        if (slot == 0)
            return;
        slot->task = register_tcb(func_001D7B50, 0, 0x5380, 0x20, 0x40000020, D_00420B10);
        slot->task->slot = slot;
        if (side < 0)
            slot->side = -(side + 1);
        if (position == 0)
            vu_copy(slot->position, actor->hand);
        else
            vu_copy(slot->position, position);
        if (direction == 0) {
            get_forward(slot->direction, actor);
        } else {
            vu_copy(slot->direction, direction);
        }
        normalize_xyz_copy_and_return_length(slot->normal, slot->direction);
        slot->kind = kind;
        vu_copy(slot->target_position, actor->opponent->center);
        if (slot->kind == 3 || slot->kind == 1) {
            Slot *slots = actor->opponent->slots;
            s32 best = -1;
            s32 i;

            slot->kind = 0;
            slot->target = 0;
            for (i = 0; i < 16; i++) {
                if (slots[i].time > 0 && slots[i].kind != 2 && slots[i].kind != 1) {
                    if (best < 0 || slots[best].distance < slots[i].distance)
                        best = i;
                }
            }
            if (best >= 0) {
                slot->kind = 1;
                slot->target = best;
                slots[slot->target].kind = 1;
                slots[slot->target].target = slot - actor->slots;
            }
        }
        notify(slot, side);
    }
}
