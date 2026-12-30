#include "m2c_prelude.h"
#include "transform_bounds.h"
#include "vu_inline.h"

s32 func_00134880(const f32 position[4], f32 *, f32 *, f32 *);
s32 func_0021EC70(s32);
void func_0022AA80(s32, void *);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void transform_vectors_with_vu_matrix(const f32 matrix[4][4]);
extern u8 g_mode_vu_render_state_context_003A7000[];
extern u8 *D_00428160;

void func_001D6800(u8 *arg0)
{
    u8 *temp_s1;
    s32 var_s0 = 1;
    u8 *src;
    union {
        s128 alignment;
        struct {
            s32 character;
            s32 visible;
        } values;
    } data;
    src = (u8 *)func_0021EC70(*((s32 *)(arg0 + 0x1350)));
    temp_s1 = src + 0x100;
    src = arg0 + 0x7E0;
    vu_copy(temp_s1, src);
    *((float *)(temp_s1 + 4)) += 2.5f;
    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    transform_vectors_with_vu_matrix((const f32(*)[4])(D_00428160 + 0x60));
    vu_transform_point(temp_s1, temp_s1);
    pop_vu_register_states(1);
    *((float *)(temp_s1 + 4)) = -(*((float *)(temp_s1 + 4)));
    *((float *)(temp_s1 + 8)) = -(*((float *)(temp_s1 + 8)));
    if (is_transform_position_rejected_by_bounds(0, (const f32 *)temp_s1, 0.0f)) {
        var_s0 = 0;
    }
    func_00134880((const f32 *)temp_s1, (f32 *)temp_s1, (f32 *)(temp_s1 + 4), (f32 *)(temp_s1 + 8));
    {
        float *screen_y = (float *)(temp_s1 + 4);
        float y = *screen_y;
        *screen_y = y - 16.0f;
        data.values.character = *((s32 *)(arg0 + 0x1350));
        data.values.visible = var_s0;
        func_0022AA80(0x33, &data);
    }
}
