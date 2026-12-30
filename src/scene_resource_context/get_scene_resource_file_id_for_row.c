#include "m2c_prelude.h"

M2C_UNK memset_00125858();
extern u8 D_00403CB4[];
extern s32 D_00428220;

s32 *get_scene_resource_file_id_for_row(s32 arg0) {
    memset_00125858(&D_00428220, 0, 4);
    D_00428220 = *(s32 *)(D_00403CB4 + (arg0 * 0x5C));
    return &D_00428220;
}
