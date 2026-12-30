#include "m2c_prelude.h"
#include "vu_inline.h"
void func_00218540(s32);
f32 normalize_vector3_in_place(f32 *);
void or_shared_state_mask_group_b(s32);
typedef union { u128 align; f32 lane[4]; } Vector;
typedef struct {
    void *position;
    f32 *direction;
    u8 pad08[4];
    s32 mode;
    s32 actor;
    u8 pad14[12];
    s16 type, field22, field24;
} ShotRequest;
extern void (*const D_004212F4[])();
extern u8 *D_00428160;
extern u8 D_004048E0[16];
void func_002194C0(ShotRequest *arg0)
{
    Vector local;
    s32 actor_index = arg0->actor;
    u32 offset = actor_index * 0x2030u;
    u8 *actor = D_00428160 + offset + 0x830;
    switch (arg0->mode) {
    case 0:
        or_shared_state_mask_group_b(-1);
        func_00218540(arg0->actor);
        {
            u8 *dst;
            u8 *src = actor + 0x650;
            vu_copy(D_004048E0, src);
        }
        {
            u8 *dst = (u8 *)local.lane;
            u8 *src = *((u8 **)(actor + 0x1354)) + 0xD0;
            vu_copy(dst, src);
        }
        normalize_vector3_in_place(local.lane);
        arg0->direction = local.lane;
        break;

    case 1: {
        u8 *dst = (u8 *)local.lane;
        u8 *src = actor + 0x650;
        vu_subtract(dst, src, D_004048E0);
    }
        normalize_vector3_in_place(local.lane);
        arg0->direction = local.lane;
        break;
    }

    arg0->type = 20;
    arg0->field22 = 0;
    arg0->field24 = 0;
    arg0->position = actor + 0x650;
    D_004212F4[0](arg0);
    arg0->position = actor + 0x6F0;
    D_004212F4[0](arg0);
    arg0->position = actor + 0x700;
    D_004212F4[0](arg0);
    arg0->position = actor + 0x6B0;
    D_004212F4[0](arg0);
    arg0->position = actor + 0x6C0;
    D_004212F4[0](arg0);
    arg0->position = actor + 0x680;
    D_004212F4[0](arg0);
}
