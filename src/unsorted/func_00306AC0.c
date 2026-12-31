#include "m2c_prelude.h"

typedef struct Root {
    u8 unknown_00[0x38];
    void *node;
} Root;
typedef struct Scene {
    u8 unknown_000[0x40];
    Root *root;
    u8 unknown_044[8];
    s32 is_done;
    u8 unknown_050[0x24];
    void *effect;
    u8 unknown_078[0x214];
    s32 unknown_28C;
    s32 unknown_290;
    s32 time;
} Scene;
extern Scene *D_00428554;
extern f32 D_0042803C;
extern f32 D_004960D0[];
extern s8 D_0057E940[];
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_0020B650(void *);
extern void func_002A4390(void *, f32);

static inline f32 absolute(f32 value)
{
    f32 result;

    asm volatile {
        abs.s result, value
    }
    return result;
}

void func_00306AC0(void)
{
    s32 *times = &D_00428554->unknown_28C;

    D_00428554->time++;
    if (D_00428554->is_done == 0 && absolute(D_0042803C * (times[2] - 140)) == 0.0f && D_0057E940[0] == 1) {
        func_00145200(1, 0, D_004960D0[0]);
        if (!(D_004960D0[0] <= 0.0f))
            func_00145040(1, 0, 7, 0);
    }
    func_0020B650(D_00428554->root->node);
    if (D_00428554->effect != 0)
        func_002A4390(D_00428554->effect, 1.0f);
}
