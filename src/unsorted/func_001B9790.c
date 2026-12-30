#include "m2c_prelude.h"
#include "vu_inline.h"

void func_001AD910(void *);
void func_001DE180(void *, s32);
void advance_character_frame_state_with_unit_scale(void *character_state, s32 preserve_terminal_state);
void record_character_animation_status_event(s32 selector, void *character_state);
void scale_vector4(f32 scale, f32 destination[4], const f32 source[4]);
s32 select_character_render_action_callback(void *character_state);
s32 select_character_render_callback_from_animation_state(void *character_state);
void set_character_animation_transform(void *character_state);
f32 sinf(f32);
typedef void (*CharacterRenderActionCallback)(void *character_state);
extern CharacterRenderActionCallback const D_0041FAD0[52];
extern u8 *D_00428160;

static inline void update_render_transition_flags(u8 *character, s32 event)
{
  if (event == -1)
  {
    event = *(s16 *) (character + 0xCAC);
  }
  switch (event)
  {
    case 0: *(u16 *) (character + 0xCB2) = 1; break;
    case 1: *(u16 *) (character + 0xCB2) = 2; break;
    case 4: *(u16 *) (character + 0xCB2) = 4; break;
    case 5: *(u16 *) (character + 0xCB2) = 8; break;
    case 6: *(u16 *) (character + 0xCB2) = 0x10; break;
    case 7:
    case 8: *(u16 *) (character + 0xCB2) = 0x20; break;
    case 9: *(u16 *) (character + 0xCB2) = 0x40; break;
    case 11: *(u16 *) (character + 0xCB2) = 0x80; break;
    default: *(u16 *) (character + 0xCB2) = 0; break;
  }
  if (*(s8 *) (character + 0x2010) != 0)
  {
    *(u16 *) (character + 0xCB2) |= 0x8000;
  }
  if (*(s8 *) (character + 0x2011) != 0)
  {
    *(u16 *) (character + 0xCB2) |= 0x4000;
  }
}

void func_001B9790(u8 *arg0)
{
    union {
        f32 elements[4];
        u128 requiredVuAlignment;
    } sp40;
    f32 response;
    s8 *actor_bytes;
    f32 elapsed;
    f32 scale;
    f32 motion_response;
    s32 motion_flags;
    s32 callback_index;
    u8 *position;
    actor_bytes = (s8 *)arg0;
    scale = *((f32 *)(D_00428160 + 0x8930)) * *((f32 *)(arg0 + 0xC9C));
    {
        f32 lim = *((f32 *)(actor_bytes + 0x1810));
        response = 1.0f - *((f32 *)(actor_bytes + 0xCB8)) / lim;
    }
    motion_response = (0.0f > response) ? (0.0f) : (response);
    if (!(motion_response <= 0.0f)) {
        motion_response = sinf(1.5707964f * motion_response);
        motion_response = motion_response * motion_response;
    }
    scale_vector4(motion_response * scale, sp40.elements, (const f32 *)(arg0 + 0xD0));
    position = arg0 + 0x40;
    vu_add(position, position, &sp40);
    advance_character_frame_state_with_unit_scale(arg0, 0);
    elapsed = *((f32 *)(actor_bytes + 0xCB8));
    if (elapsed < 10.0f) {
        *((f32 *)(actor_bytes + 0xC58)) = 10.0f * sinf(1.5707964f * (elapsed / 10.0f));
        *((f32 *)(actor_bytes + 0xC60)) = *((s32 *)(actor_bytes + 0xC5C)) - *((f32 *)(actor_bytes + 0xC58));
    }
    if (*((f32 *)(actor_bytes + 0xC60)) <= 15.0f) {
        update_render_transition_flags(arg0, 0);
    }
    if (*((s32 *)(actor_bytes + 0xC64)) != 0 ||
        !(*((f32 *)(actor_bytes + 0xCB8)) < *((f32 *)(actor_bytes + 0x1808)))) {
        motion_flags = *((s32 *)(*((u8 **)(actor_bytes + 0xB74)) + 0x10));
        *((s32 *)(actor_bytes + 0x1868)) = 1;
        if (!(motion_flags & 3) && *(actor_bytes + 0x1FF9) != 0) {
            if ((*((f32 *)(arg0 + 0x44)) - *((f32 *)(*((u8 **)(arg0 + 0xBB4)) + 0xC)) -
                     *((f32 *)(arg0 + 0x1848)) <=
                 0.0f)
                    ? (1)
                    : (0)) {
                *(actor_bytes + 0x1FF9) = 0;
                *((s32 *)(actor_bytes + 0x1868)) = *((s32 *)(actor_bytes + 0x1868)) | 8;
            }
        }
        set_character_animation_transform(arg0);
        *((s16 *)(actor_bytes + 0xCB4)) = 0;
        func_001DE180(arg0, 0);
        if (motion_flags & 1) {
            *((s16 *)(actor_bytes + 0xCB4)) = 0;
            callback_index = 0x12;
            func_001AD910(arg0 + 0x1360);
        } else {
            if (motion_flags & 2) {
                *((s16 *)(actor_bytes + 0xCB4)) = 1;
                callback_index = 0x12;
                func_001AD910(arg0 + 0x1360);
            } else {
                if (*((s16 *)(actor_bytes + 0x13A4)) > -1) {
                    callback_index = select_character_render_action_callback(arg0);
                } else {
                    callback_index = select_character_render_callback_from_animation_state(arg0);
                }
                if (callback_index == 0) {
                    *((s16 *)(actor_bytes + 0xCB4)) = 1;
                } else {
                    *((s16 *)(actor_bytes + 0xCB4)) = 0;
                }
            }
        }
        *(actor_bytes + 0x2004) = 1;
        *(actor_bytes + 0x1FFB) = 1;
        if (callback_index != 0xF) {
            *((s16 *)(actor_bytes + 0xCB6)) = 0;
        }
        *(actor_bytes + 0x2006) = 0;
        D_0041FAD0[callback_index](arg0);
        record_character_animation_status_event(1, arg0);
    }
}
