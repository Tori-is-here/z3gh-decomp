#include "m2c_prelude.h"

extern M2C_UNK D_00403090[];
extern M2C_UNK D_00403CBC[];
extern s32 g_scene_resource_context_clear_target[];
extern s32 D_004D27E0[];

u8 *get_current_collision_scene_record(void) {
    s32 a = *g_scene_resource_context_clear_target;
    s32 b = *D_004D27E0;
    s32 idx = *(s32 *)((u8 *)&(*D_00403CBC) + (a * 0x5C) + (b << 5));
    return (u8 *)&(*D_00403090) + ((idx * 5) << 4);
}
