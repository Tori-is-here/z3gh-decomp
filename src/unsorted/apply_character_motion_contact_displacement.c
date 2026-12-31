#include "m2c_prelude.h"
#include "vu_inline.h"

typedef union {
    u128 alignment;
    f32 v[4];
} Vec;
typedef struct {
    Vec center;
    f32 radius;
    f32 radius2;
} Query;
typedef struct {
    Vec point;
    Vec normal;
    s32 kind;
    u8 tail[12];
} Contact;
#define FIELD(type, object, offset) (*(type *)((object) + (offset)))

extern Contact *D_004279CC;
extern u8 *g_render_data_base;

extern s32 func_00202080(Query *, f32 *, s32);
extern void set_collision_state_bit_1(void);
extern void clear_collision_dispatch_pending(void);
extern f32 distance_between_xyz_points(f32 *, f32 *);
extern f32 normalize_xyz_copy_and_return_length(f32 *, f32 *);
extern f32 dot_product_xyz(f32 *, f32 *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32,f32 *,f32 *);
extern void scale_vector4(f32,f32 *,f32 *);
extern void apply_character_animation_constraint_transform(void *,s32);

void apply_character_motion_contact_displacement(u8 *actor)
{
    Query query;
    Vec displacement;
    Vec total;
    Vec normal;
    Vec correction;
    Vec unit;
    Vec own_facing;
    Vec peer_facing;
    s32 count;
    s32 primary;
    s32 secondary;
    Contact *records;
    s32 i;
    if (FIELD(s8, actor, 0x1FFB) == 0)
        return;
    {
        Vec *dst = &query.center;
        u8 *src = actor + 0x650;
        vu_copy(dst, src);
    }
    query.radius = 8.0f;
    query.radius2 = query.radius * query.radius;
    {
        Vec *dst = &displacement;
        u8 *src = actor + 0x650;
        vu_subtract(dst, src, actor + 0x7B0);
    }
    if (FIELD(s8, actor, 0x1FFC) != 0)
    {
        set_collision_state_bit_1();
        FIELD(s8, actor, 0x1FFC) = 0;
    }
    count = func_00202080(&query, displacement.v, 0);
    clear_collision_dispatch_pending();
    records = D_004279CC;
    primary = 0;
    secondary = 0;
    {
        Vec *dst = &total;
        vu_clear(dst);
    }
    for (i = 0; i < count; ++i)
    {
        f32 depth;
        if (records[i].kind == 1)
        {
            if (primary == 0)
            {
                Vec *dst = &total;
                vu_clear(dst);
                secondary = 0;
            }
            primary++;
        }
        else
        {
            if (primary > 0)
                continue;
            secondary++;
        }
        depth = query.radius - distance_between_xyz_points(query.center.v, records[i].point.v);
        {
            Vec *dst = &normal;
            Vec *src = &records[i].normal;
            vu_copy(dst, src);
        }
        normal.v[1] = 0.0f;
        if ((primary > 1) || (secondary > 1))
        {
            normalize_xyz_copy_and_return_length(unit.v, total.v);
            if (dot_product_xyz(normal.v, unit.v) < 0.5f)
            {
                if (records[i].kind == 1)
                    primary--;
                else
                    secondary--;
            }
        }
        scale_normalize_xyz_copy_and_return_length(depth, correction.v, normal.v);
        {
            void *dst = &total;
            Vec *src = &correction;
            vu_add(dst, dst, src);
        }
    }

    primary = primary > 0 ? primary : secondary;
    if (primary <= 0)
        return;
    scale_vector4(1.0f / (f32)primary, total.v, total.v);
    {
        u8 *dst = actor + 0x40;
        Vec *src = &total;
        vu_add(dst, dst, src);
    }
    apply_character_animation_constraint_transform(actor, -1);
    if (FIELD(s8, g_render_data_base, 0x8AF0) == 0)
    {
        f32 combined;
        f32 d;
        {
            Vec *dst = &own_facing;
            u8 *src = actor + 0x80;
            vu_copy(dst, src);
        }
        {
            Vec *dst = &peer_facing;
            u8 *src = FIELD(u8 *, actor, 0x1354) + 0x80;
            vu_copy(dst, src);
        }
        own_facing.v[1] = 0.0f;
        peer_facing.v[1] = 0.0f;
        {
            u8 *peer = FIELD(u8 *, actor, 0x1354);
            u8 *own_config = FIELD(u8 *, actor, 0xBB4);
            u8 *peer_config = FIELD(u8 *, peer, 0xBB4);
            f32 own_radius = FIELD(f32, own_config, 0x10);
            f32 peer_radius = FIELD(f32, peer_config, 0x10);
            combined = 3.0f + (own_radius + peer_radius);
        }
        d = distance_between_xyz_points(own_facing.v, peer_facing.v);
        if (!((0.5f * (combined - d)) <= 0.0f))
            FIELD(s8, g_render_data_base, 0x8AF0) = 1;
    }
    if (FIELD(s8, g_render_data_base, 0x8AF0) != 0)
    {
        u8 *dst = FIELD(u8 *, actor, 0x1354) + 0x40;
        Vec *src = &total;
        vu_add(dst, dst, src);
        apply_character_animation_constraint_transform(FIELD(u8 *, actor, 0x1354), -1);
    }
}
