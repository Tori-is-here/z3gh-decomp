#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *g_render_data_base;
static inline s32 is_timed(u8 *render)
{
    return *(s8 *)(render + 0x8AF2) != 0 && *(f32 *)(render + 0x895C) > 0.0f;
}
static inline s32 frozen_side(u8 *render)
{
    return is_timed(render) ? *(s8 *)(render + 0x8AF3) : -1;
}
static inline s32 has_no_event(u8 *render)
{
    s32 event = *(s16 *)(render + 0x8984) != 0;
    return !event;
}
static inline s32 is_frozen(u8 *render, s32 side)
{
    return side == frozen_side(render) && has_no_event(render);
}
static inline s32 is_halted(s32 side)
{
    u8 *render = g_render_data_base;
    s32 halted;
    if (render)
        halted = *(s32 *)(render + 0x892C) != 0 || is_frozen(render, side);
    else
        halted = 0;
    return halted;
}
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Actor { u8 unknown_00[0x38]; s32 life; } Actor;
typedef struct Part { u8 unknown_00[0x50]; Vector rotation, position; Actor *first, *second; s32 joint; s32 unknown_7C; } Part;
typedef struct Parts { Part parts[2]; s16 unknown_100, count; } Parts;
typedef struct Pack { u8 unknown_000[0x348]; void *models[12]; } Pack;
extern Parts *D_00427A54;
extern Pack D_00542430;
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void rotate_loaded_vu_matrix_about_y(s32);
extern void motion_matrix_to_quaternion(void *, void *);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void func_0020BA90(void *);
extern void func_0020B650(void *);
static inline void vu_store_position_offset(void *dst, void *b)
{
    asm volatile {
        vmove.xyzw vf1, vf31
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}
#define S32(o) (*(s32 *)(character + (o)))
static inline void update_actor(Actor **actor)
{
    if (*actor) {
        func_0020B650(*actor);
        if ((*actor)->life < 0)
            *actor = 0;
    }
}
static inline Actor *create_actor(s32 number, s32 side)
{
    void *model;
    if (number < 0 || number > 1)
        number = 0;
    model = D_00542430.models[number ? 11 : 10];
    return create_ordered_resource_record_with_children(model, side ? 0x400080 : 0x400040, 0);
}
static inline void place_part(Part *part, u8 *character)
{
    push_vu_register_state(0);
    vu_load_transform(*(u8 **)(*(u8 **)(character + 0xB88) + 0x408) + part->joint * 0x40);
    rotate_loaded_vu_matrix_about_y(S32(0x17A4));
    motion_matrix_to_quaternion(&part->rotation, 0);
    vu_store_position(&part->position);
    vu_store_position_offset(&part->position, character + 0x40);
    pop_vu_register_states(1);
}
void func_00246EA0(void)
{
    Part *part;
    u8 *character;
    s32 i;
    for (i = 0; i < D_00427A54->count; i++) {
        character = g_render_data_base + i * 0x2030 + 0x830;
        part = &D_00427A54->parts[i];
        if (!*(s8 *)(character + 0xCBD) && S32(0xB9C) == 14) {
        if (!is_halted(i)) {
            place_part(part, character);
            if (*(s16 *)(character + 0xCAC) == 5 || *(s16 *)(character + 0xCAC) == 9) {
                if (!part->second) {
                    part->second = create_actor(S32(0xBA0), i);
                }
            } else if (part->second) {
                func_0020BA90(part->second);
            }
            update_actor(&part->first);
            update_actor(&part->second);
        }
        }
    }
}
