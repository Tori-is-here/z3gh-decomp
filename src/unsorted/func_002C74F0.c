#include "m2c_prelude.h"

typedef struct Scene { u8 unknown_000[0x100]; s16 count; } Scene;
typedef struct State { u8 unknown_000[0x1C0]; s32 flags; } State;
extern Scene *D_00427A54;
extern u32 D_00427918;
extern State *D_00427D24;
extern void queue_zbuf_register_update(u32, u32);
extern void func_002C5EF0(void);
extern s32 update_render_state_token_pair(s32, u32);
void func_002C74F0(void)
{
    u32 token;
    if (D_00427A54->count != 1)
        return;
    token = D_00427918;
    queue_zbuf_register_update(2, 1);
    if (D_00427D24->flags & 1)
        func_002C5EF0();
    queue_zbuf_register_update(2, 0);
    update_render_state_token_pair(0, token);
}
