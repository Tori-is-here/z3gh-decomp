#include "m2c_prelude.h"
#include <stddef.h>
#include "vu_inline.h"

typedef union {
    u128 alignment;
    f32 lane[4];
} ClothWorkVector;

typedef struct {
    ClothWorkVector position;
    u8 pad10[0x20];
    ClothWorkVector velocity;
    ClothWorkVector force;
    u8 pad50[0x14];
    f32 drag;
    u8 pad68[8];
    u32 flags;
    u8 pad74[0xC];
} ClothIntegrationVertex;

typedef struct {
    u8 pad00[0x54];
    ClothIntegrationVertex *vertices;
    u8 pad58[0x12];
    s16 vertex_count;
    u8 pad6C[4];
    f32 step;
    f32 floor;
} ClothIntegrationGrid;

extern ClothIntegrationGrid *D_0042817C;
extern u32 get_render_feature_flags(void);
extern void scale_vector4(f32 *, const f32 *, f32);

typedef char ClothIntegrationLayout[(sizeof(ClothIntegrationVertex)==0x80 &&
    offsetof(ClothIntegrationVertex,flags)==0x70 &&
    offsetof(ClothIntegrationGrid,step)==0x70) ? 1 : -1];

void integrate_character_cloth_vertices(void)
{
    ClothWorkVector work;
    ClothIntegrationGrid *grid = D_0042817C;
    ClothIntegrationVertex *v;
    s32 count;
    s32 clamp_floor;
    f32 step;
    f32 floor;
    if (get_render_feature_flags() & 4u)
        clamp_floor = 0;
    else
        clamp_floor = 1;
    v = grid->vertices;
    count = grid->vertex_count;
    step = grid->step;
    floor = grid->floor;
    do {
        if (!(v->flags & 1u)) {
            ClothWorkVector *velocity;
            f32 *out = work.lane;
            const f32 *force = v->force.lane;
            scale_vector4(out, force, step);
            velocity = &v->velocity;
            vu_add(velocity, velocity, &work);
            scale_vector4(v->velocity.lane, v->velocity.lane, v->drag);
            vu_add(v, v, &v->velocity);
            {
                ClothWorkVector *force = &v->force;
                vu_clear(force);
            }
            if (clamp_floor && v->position.lane[1] < floor)
                v->position.lane[1] = floor;
        }
        --count;
        ++v;
    } while (count != 0);
}
