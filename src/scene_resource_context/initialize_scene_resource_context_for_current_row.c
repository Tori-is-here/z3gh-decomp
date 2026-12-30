#include "m2c_prelude.h"

M2C_UNK bind_planet_context_resource_references();
M2C_UNK initialize_planet_context_record();
M2C_UNK prepare_scene_resource_context_from_request();
M2C_UNK process_scene_resource_block_once();
extern u8 D_00403CB8[];
extern s32 g_scene_resource_context_clear_target[];
extern s32 D_004D27C0[];
extern s32 D_004D27C4[];
extern s32 D_004D27C8[];
extern s32 D_004D27CC[];
extern s32 D_004D27E0[];

void initialize_scene_resource_context_for_current_row(void)
{
    s32 *new_var;
    prepare_scene_resource_context_from_request(g_scene_resource_context_clear_target);
    if (((void *)(*(new_var = D_004D27C4))) != 0) {
        process_scene_resource_block_once(*D_004D27C4);
    }
    if (((void *)(*D_004D27C8)) != 0) {
        process_scene_resource_block_once(*D_004D27C8);
    }
    if (((void *)(*D_004D27C0)) != 0) {
        process_scene_resource_block_once(*D_004D27C0);
    }
    if (*D_004D27CC != 0) {
        process_scene_resource_block_once(*D_004D27CC);
    }
    initialize_planet_context_record(g_scene_resource_context_clear_target);
    bind_planet_context_resource_references(g_scene_resource_context_clear_target);
    *D_004D27E0 = *((s32 *)(D_00403CB8 + *g_scene_resource_context_clear_target * 0x5C));
}
