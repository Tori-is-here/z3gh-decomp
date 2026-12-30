#include "m2c_prelude.h"

typedef struct { f32 at_cap, at_ground; } CollisionHeightBlend;
typedef struct { f32 x, y, z; } CollisionSamplePosition;

extern u8 D_003E9030[];
extern s32 g_scene_resource_context_clear_target[], D_004D27E0[];
struct CollisionHeightQueryContext;
extern f32 query_collision_height(f32, f32, struct CollisionHeightQueryContext *);

f32 func_001B24D0(CollisionSamplePosition *position)
{
    u8 *row = D_003E9030 + *g_scene_resource_context_clear_target * 16;
    CollisionHeightBlend *blend = (CollisionHeightBlend *)(row + *D_004D27E0 * 8);
    f32 height = position->y - query_collision_height(position->x, position->z, NULL);
    f32 at_cap;
    f32 weight;
    if (height < 0.0f) {
        height = 0.0f;
    }
    if (!(height <= 125.0f)) {
        height = 125.0f;
    }
    at_cap = blend->at_cap;
    weight = (125.0f - height) / 125.0f;
    return at_cap + weight * (blend->at_ground - at_cap);
}
