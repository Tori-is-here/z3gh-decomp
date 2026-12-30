#include "m2c_prelude.h"

#include "vector_math.h"
#include "vu_inline.h"
void func_001AD910(void *);
void func_001C47C0(u8 *, float *);
void reset_character_animation_action_state(void *);
void set_character_animation_transform(u8 *);
void set_character_status_property_value_if_valid(void *, s32, u16);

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

typedef struct {
    s8 pad_0[0xB70];
    s32 unk_B70;
    s8 pad_B74[0x138];
    s16 unk_CAC;
    s16 unk_CAE;
    s16 unk_CB0;
    u16 unk_CB2;
    s16 unk_CB4;
    s8 pad_CB6[0x2];
    s32 unk_CB8;
    s8 pad_CBC[0x1];
    s8 unk_CBD;
    s8 pad_CBE[0xAB2];
    s32 unk_1770;
    s32 unk_1774;
    s8 pad_1778[0x86];
    s16 unk_17FE;
    s8 pad_1800[0x4];
    f32 unk_1804;
    s8 pad_1808[0x4];
    f32 unk_180C;
    s8 pad_1810[0x10];
    s16 unk_1820;
    s8 pad_1822[0x46];
    s32 unk_1868;
    s8 pad_186C[0x78D];
    s8 unk_1FF9;
    s8 pad_1FFA[0x3];
    s8 unk_1FFD;
    s8 pad_1FFE[0x5];
    s8 unk_2003;
    s8 pad_2004[0xC];
    s8 unk_2010;
    s8 unk_2011;
} S_actor;

void func_001B9530(S_actor *actor)
{
    s16 *repeat_count;
    u8 *negate_vector;
    s16 flag;
    actor->unk_CAE = actor->unk_CAC;
    actor->unk_CAC = 0x1A;
    if (actor->unk_CAE == actor->unk_CAC) {
        repeat_count = (s16 *)(((s8 *)actor) + 0xCB0);
        *repeat_count += 1;
    } else {
        actor->unk_CB0 = 0;
    }
    update_character_route_mask((u8 *)actor, -1);
    if (actor->unk_2010 != 0) {
        actor->unk_CB2 = actor->unk_CB2 | 0x8000;
    }
    if (actor->unk_2011 != 0) {
        actor->unk_CB2 = actor->unk_CB2 | 0x4000;
    }
    actor->unk_1868 = 1;
    set_character_animation_transform((u8 *)actor);
    actor->unk_B70 = actor->unk_17FE + 0x70;
    if (actor->unk_1FF9) {
        actor->unk_B70 += 0x100;
    }
    reset_character_animation_action_state(actor);
    actor->unk_CB8 = 0;
    flag = 1;
    actor->unk_2003 = 0;
    actor->unk_1FFD = flag;
    actor->unk_1820 = 0;
    actor->unk_CBD = 0;
    if (actor->unk_17FE == 0xC) {
        flag = 1;
    } else {
        flag = 0;
    }
    actor->unk_CB4 = flag;
    func_001C47C0((u8 *)actor, (f32 *)(((u8 *)actor) + 0xD0));
    negate_vector = (u8 *)actor;
    negate_vector += 0xD0;
    vu_negate(negate_vector, negate_vector);
    scale_normalize_xyz_copy_and_return_length((f32 *)(((u8 *)actor) + 0xD0),
                                               (const f32 *)(((u8 *)actor) + 0xD0), actor->unk_1804);
    func_001AD910(((u8 *)actor) + 0x1360);
    actor->unk_1770 = 0;
    actor->unk_1774 = 0;
    actor->unk_180C = 90.0f;
    set_character_status_property_value_if_valid(actor, 0x1D, 0);
}
