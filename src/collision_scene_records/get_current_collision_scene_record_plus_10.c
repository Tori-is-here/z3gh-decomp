#include "m2c_prelude.h"

extern u8 D_00403090[];
extern u8 D_00403CBC[];
extern s32 g_scene_resource_context_clear_target[];
extern s32 D_004D27E0[];

u8 *get_current_collision_scene_record_plus_10(void) {
    return &(*D_00403090) + (*(s32 *)(((*D_004D27E0) << 5) + (&(*D_00403CBC) + ((*g_scene_resource_context_clear_target) * 0x5C))) * 0x50) + 0x10;
}
