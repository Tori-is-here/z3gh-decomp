#include "m2c_prelude.h"
#include "task_callback.h"

void func_00273480(void);
void func_00273770(void);
s32 query_render_animation_mask(s32 a, f32 b);
extern f32 D_0042803C;
typedef struct { u8 pad[0x1C]; s32 *tbl; } Sub;
typedef struct { u8 pad[0x14]; Sub *sub; u8 pad2[0x40 - 0x18]; s32 idx; u8 pad3[4]; s32 x48; } Obj;
extern Obj *D_00428398;
extern void func_00273930();

void func_00273DA0(void *arg0)
{
    func_00273770();
    func_00273480();
    if (query_render_animation_mask(D_00428398->sub->tbl[D_00428398->idx], D_00428398->x48 * D_0042803C) !=
        0xFF) {
        return;
    }
    *((TaskCallback *)(((u8 *)arg0) + 0x1C)) = checked_callback(func_00273930);
}
