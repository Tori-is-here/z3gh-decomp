#include "m2c_prelude.h"

extern s8 D_00420870[][2];
extern s32 g_scene_resource_context_clear_target[];
extern s32 D_004D27E0[];

s32 func_001CE370(s32 arg0, s32 *arg1) {
    *arg1 = D_00420870[g_scene_resource_context_clear_target[0]][D_004D27E0[0]];
    return 1;
}
