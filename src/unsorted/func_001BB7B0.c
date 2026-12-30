#include "m2c_prelude.h"
#include "character_animation_action_abi.h"
#include "vector_math.h"
#include <stddef.h>
#include "vu_inline.h"
typedef struct Obj_001BA070_a0 Obj_001BA070_a0;

typedef struct RenderFrameContext {
    u8 pad_0000[0x8930];
    f32 frame_step;
    u8 pad_8934[0x50];
    s16 animation_gate;
    u8 pad_8986[0x162];
    s32 animation_flags;
    u8 pad_8AEC[0x14];
} RenderFrameContext;
typedef union AlignedActorVector {
    f32 lanes[4];
    u128 quadword;
} AlignedActorVector;

typedef struct ContactDescriptor {
    s16 side;
    s16 duration;
} ContactDescriptor;

typedef struct CharacterContactState {
    u8 pad_00[0x44];
    s16 active;
    u8 pad_46[0xA];
    s32 distance;
    u8 pad_54[4];
    s32 first_ring_index;
    s32 descriptor_index;
    s32 third_ring_index;
    ContactDescriptor first_ring[32];
    ContactDescriptor facing[32];
    ContactDescriptor third_ring[32];
} CharacterContactState;

/* Native actor slots start at render context +0x830 and use 0x2020 strides. */
struct Obj_001BA070_a0 {
    union { f32 matrix[4][4]; u128 quad[4]; } transform;
    AlignedActorVector position; /* 0x40 */
    u8 pad_50[0x80];
    AlignedActorVector movement; /* 0xD0 */
    u8 pad_E0[0xBBC];
    f32 unk_C9C; /* 0xc9c */
    u8 pad_CA0[0x16];
    s16 unk_CB6; /* 0xcb6 */
    f32 unk_CB8; /* 0xcb8 */
    u8 pad_CBC[0x6A4];
    CharacterContactState contacts; /* 0x1360 */
    u8 pad_1544[0x268];
    s32 unk_17AC; /* 0x17ac */
    u8 pad_17B0[0x98];
    f32 unk_1844; /* 0x1844 */
    u8 pad_1848[0x5C];
    f32 unk_18A4; /* 0x18a4 */
    u8 pad_18A8[0x74C];
    s8 unk_1FF8; /* 0x1ff8 */
    s8 unk_1FF9; /* 0x1ff9 */
    s8 unk_1FFA; /* 0x1ffa */
    s8 unk_1FFB; /* 0x1ffb */
    u8 pad_1FFC[0x8];
    s8 unk_2004; /* 0x2004 */
    u8 pad_2005[0x1];
    s8 unk_2006; /* 0x2006 */
    u8 pad_2007[0xc];
    s8 unk_2013; /* 0x2013 */
};

s32 func_001E9C80(void *);
void advance_character_frame_state_with_unit_scale(void *, s32);
s32 is_phase_in_window_centered_at_180(s32, f32);
s32 query_character_relative_side(void *);
void record_character_animation_status_event(s32, void *);
void update_character_contact_query_state(void *, s32);
extern void (*const D_0041FAD0[])();
extern u8 *D_00428160;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34], gap at: 0x8. */
static inline s32 select_facing_reaction(Obj_001BA070_a0 *actor, const s16 *contact_side, s32 default_action, s32 flags)
{
  if (flags == 0)
  {
    if (is_phase_in_window_centered_at_180(actor->unk_17AC, 180.0f))
    {
      s32 side = *contact_side;
      if (side == -1)
        return 0x25;
      if (side == 1)
        return 0x24;
    }
    else
    {
      s32 side = *contact_side;
      if (side == -1)
        return 0x24;
      if (side == 1)
        return 0x25;
    }
  }
  return default_action;
}
void func_001BB7B0(Obj_001BA070_a0 *arg0)
{
    union {
        f32 vector[4];
        u128 alignment;
    } sp40;
    f32 temp_f20;
    const s16 *temp_s0_2;
    const s16 *temp_s0_3;
    CharacterContactState *temp_a1;
    s32 temp_v0;
    s32 var_v0;
    u8 *temp_v1_3;
    const RenderFrameContext *temp_s0;
    temp_s0 = (const void *)D_00428160;
    temp_f20 = temp_s0->frame_step * arg0->unk_C9C;
    advance_character_frame_state_with_unit_scale(arg0, 0);
    update_character_contact_query_state(arg0, 0);
    if (arg0->unk_2013 <= 0 && arg0->unk_1FF9 != 0) {
        if (-1 < arg0->contacts.active) {
            if (arg0->unk_1FF8 >= 2 && arg0->unk_CB8 <= 6.0f) {
                temp_a1 = &arg0->contacts;
                if (arg0->contacts.distance >= -6 && arg0->contacts.distance < 7) {
                    temp_s0_2 = &temp_a1->facing[temp_a1->descriptor_index].side;
                    if (D_00428160 != 0) {
                        var_v0 = ((const RenderFrameContext *)D_00428160)->animation_flags;
                        var_v0 = var_v0 & 0x2000;
                    } else {
                        var_v0 = 0;
                    }
                    if (var_v0 == 0) {
                        if (is_phase_in_window_centered_at_180(arg0->unk_17AC, 180.0f)) {
                            s32 side = *temp_s0_2;
                            if (side == -1)
                                var_v0 = 0x25;
                            else if (side == 1)
                                var_v0 = 0x24;
                            else
                                goto early_default;
                        } else {
                            s32 side = *temp_s0_2;
                            if (side == -1)
                                var_v0 = 0x24;
                            else if (side == 1)
                                var_v0 = 0x25;
                            else
                                goto early_default;
                        }
                    } else {
                    early_default:
                        var_v0 = 0x23;
                    }
                    arg0->unk_2004 = 1;
                    arg0->unk_1FFB = 1;
                    if (var_v0 != 0xF) {
                        arg0->unk_CB6 = 0;
                    }
                    arg0->unk_2006 = 0;
                    D_0041FAD0[var_v0](arg0);
                    record_character_animation_status_event(1, arg0);
                    return;
                }
                goto block_37;
            }
            if (arg0->unk_1FFA > 0) {
                arg0->unk_1FFA = -1;
            }
            goto block_37;
        }
        if (arg0->unk_1FF8 >= 2 && arg0->unk_CB8 <= 0.1f + temp_f20) {
            temp_v0 = func_001E9C80(arg0);
            if (temp_v0 >= 0) {
                arg0->unk_2004 = 1;
                arg0->unk_1FFB = 1;
                if (temp_v0 != 0xF) {
                    arg0->unk_CB6 = 0;
                }
                arg0->unk_2006 = 0;
                D_0041FAD0[temp_v0](arg0);
                record_character_animation_status_event(1, arg0);
                return;
            }
        }
    }
block_37:
    if (arg0->unk_1FFA < 0) {
        arg0->unk_1FFA = 0;
    }

    if (arg0->unk_1FF9 != 0) {
        f32 *movement_step = sp40.vector;
        const f32 *movement_delta = arg0->movement.lanes;
        scale_vector4(movement_step, movement_delta, temp_f20);
        temp_v1_3 = (u8 *)arg0->position.lanes;
        vu_add(temp_v1_3, temp_v1_3, &sp40);
        scale_vector4(arg0->movement.lanes, arg0->movement.lanes, 1.0f - 0.04f * temp_f20);
    } else {
        arg0->position.lanes[1] = arg0->unk_1844;
    }
    if (temp_s0->animation_gate == 0) {
        if (!(arg0->unk_CB8 < 30.0f)) {
            func_001DE180(arg0, 0);
        }
        if (arg0->unk_1FF9 == 0 && arg0->unk_1FF8 != -1 && arg0->unk_2013 == 1) {
            arg0->unk_2004 = 1;
            arg0->unk_1FFB = 1;
            arg0->unk_CB6 = 0;
            arg0->unk_2006 = 0;
            D_0041FAD0[0x2A](arg0);
            record_character_animation_status_event(1, arg0);
            return;
        }
        if (arg0->unk_1FF8 != -1 && arg0->unk_18A4 <= 0.0f) {
            if (arg0->unk_2013 == 1) {
                var_v0 = 0x2A;
            } else if (-1 < arg0->contacts.active) {
                s32 facing_flags;
                const CharacterContactState *contacts = &arg0->contacts;
                temp_s0_3 = &contacts->facing[contacts->descriptor_index].side;
                if (D_00428160 != 0) {
                    facing_flags = ((const RenderFrameContext *)D_00428160)->animation_flags;
                    facing_flags &= 0x2000;
                } else {
                    facing_flags = 0;
                }
                var_v0 = select_facing_reaction(arg0, temp_s0_3, 0x13, facing_flags);
            } else {
                var_v0 = query_character_relative_side(arg0);
            }
            arg0->unk_2004 = 1;
            arg0->unk_1FFB = 1;
            if (var_v0 != 0xF)
                arg0->unk_CB6 = 0;
            arg0->unk_2006 = 0;
            D_0041FAD0[var_v0](arg0);
            record_character_animation_status_event(1, arg0);
        }
    }
}
