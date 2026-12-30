#include "m2c_prelude.h"

#include "vector_math.h"
#include "vu_inline.h"
void func_001AD910(void *);
void func_001C47C0(u8 *, float *);
void release_character_animation_rpc_state_if_active(u8 *);
void reset_character_animation_action_state(void *);
void reset_character_animation_request_state(void *);
void set_character_animation_transform(void *);
void update_character_meta_control_target(void *);

static inline void update_character_route_mask(u8 *actor, s32 route_override)
{
  if (route_override == -1) {
    route_override = M2C_FIELD(actor, s16 *, 0xCAC);
  }
  switch (route_override)
  {
    case 0:
      M2C_FIELD(actor, u16 *, 0xCB2) = 1U;
      break;

    case 1:
      M2C_FIELD(actor, u16 *, 0xCB2) = 2U;
      break;

    case 4:
      M2C_FIELD(actor, u16 *, 0xCB2) = 4U;
      break;

    case 5:
      M2C_FIELD(actor, u16 *, 0xCB2) = 8U;
      break;

    case 6:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x10U;
      break;

    case 7:
    case 8:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x20U;
      break;

    case 9:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x40U;
      break;

    case 11:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0x80U;
      break;

    default:
      M2C_FIELD(actor, u16 *, 0xCB2) = 0U;
      break;

  }

}

void func_001B9A80(u8 *actor)
{
    s16 *repeat_count;
    u8 *negate_vector;
    *((s16 *)(actor + 0xCAE)) = *((s16 *)(actor + 0xCAC));
    *((s16 *)(actor + 0xCAC)) = 0x19;
    if (*((s16 *)(actor + 0xCAE)) == *((s16 *)(actor + 0xCAC))) {
        repeat_count = (s16 *)(actor + 0xCB0);
        *repeat_count += 1;
    } else {
        *((s16 *)(actor + 0xCB0)) = 0;
    }
    update_character_route_mask(actor, -1);
    if (*((s8 *)(actor + 0x2010)) != 0) {
        *((u16 *)(actor + 0xCB2)) = *((u16 *)(actor + 0xCB2)) | 0x8000;
    }
    if (*((s8 *)(actor + 0x2011)) != 0) {
        *((u16 *)(actor + 0xCB2)) = *((u16 *)(actor + 0xCB2)) | 0x4000;
    }
    *((s32 *)(actor + 0x1868)) = 1;
    set_character_animation_transform(actor);
    *((s32 *)(actor + 0xB70)) = *((s16 *)(actor + 0x17FE)) + 0x40;
    if (*((s8 *)(actor + 0x1FF9)) != 0) {
        *((s32 *)(actor + 0xB70)) = *((s32 *)(actor + 0xB70)) + 0x100;
    }
    reset_character_animation_action_state(actor);
    *((f32 *)(actor + 0xCA4)) = 1.0f;
    *((f32 *)(actor + 0xCA8)) = 0.0f;
    *((s32 *)(actor + 0xCB8)) = 0;
    *(actor + 0x2003) = 0;
    *(actor + 0x1FFD) = 1;
    *((s16 *)(actor + 0x1820)) = 0;
    *(actor + 0xCBD) = 0;
    func_001C47C0(actor, (float *)(actor + 0xD0));
    negate_vector = actor + 0xD0;
    vu_negate(negate_vector, negate_vector);
    scale_normalize_xyz_copy_and_return_length((float *)(actor + 0xD0), (const float *)(actor + 0xD0),
                                               *((float *)(actor + 0x1804)));
    reset_character_animation_request_state(actor);
    release_character_animation_rpc_state_if_active(actor);
    if (*((s8 *)(actor + 0x2008)) == 0) {
        update_character_meta_control_target(actor);
    }
    func_001AD910(actor + 0x1360);
    *((s32 *)(actor + 0x1770)) = 0;
    *((s32 *)(actor + 0x1774)) = 0;
}
