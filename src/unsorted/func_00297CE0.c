#include "m2c_prelude.h"
#include "task_callback.h"

void func_002B0460(void);
void func_002C7C20(void);
extern u8 * volatile D_0055EC60[];
extern u8 * volatile D_0055ECC4[];
extern s32 D_0055ECE0[];
extern u8 * volatile D_0055ECF8[];
extern s32 D_0055ECFC[];
extern s32 D_0055ED00[];
extern s32 D_0055ED04[];
extern s32 D_0055ED24[];
extern s32 D_0055ED2C[];
extern void advance_hyper_control_scene_transition(void);

void func_00297CE0(void)
{
    *D_0055ECE0 = 0;
    *D_0055ED24 = 0;
    *D_0055ED2C = 0;
    *D_0055ED00 = 0;
    *D_0055ECFC = 0;
    *((s32 *)(*D_0055ECC4 + 0x11D4)) = -1;
    *((s32 *)(*D_0055ECC4 + 0x11D8)) = -1;
    *D_0055ED04 = 0;
    {
        u8 *source;
        source = *D_0055ECF8;
        if (source != 0) {
            *((f32 *)(*D_0055ECC4 + 0x11C0)) = *((f32 *)(source + 0x10));
            *((f32 *)(*D_0055ECC4 + 0x11C8)) = *((f32 *)(*D_0055ECF8 + 0x18));
        }
    }
    func_002C7C20();
    func_002B0460();
    {
        u8 *p = *D_0055EC60;
        set_task_callback(p, advance_hyper_control_scene_transition);
    }
}
