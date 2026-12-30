#include "m2c_prelude.h"

M2C_UNK func_00271520();
u8 * allocate_pool_block();
M2C_UNK memset_00125858();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
M2C_UNK start_scene_runtime_mode_task();
extern M2C_UNK D_00422B20[];
extern u8 *D_004283AC;

void func_0027F150(void)
{
    s8 *new_var;
    s8 *new_var2;
    s32 *part;
    if (D_004283AC != 0) {
        release_pool_block(D_004283AC);
    }
    D_004283AC = allocate_pool_block(0x1B000, 0, D_00422B20, 0x8C);
    memset_00125858(D_004283AC, 0, 0x1B000);
    start_scene_runtime_mode_task(0x3210, 0, 0x11403000, 0);
    *((s32 *)D_004283AC) = queue_file_read_by_id(0x107C4, 0, 1);
    *((s32 *)(D_004283AC + 4)) = queue_file_read_by_id(0x107C5, 0, 1);
    *((s32 *)(D_004283AC + 8)) = queue_file_read_by_id(0x10A67, 0, 1);
    *((s32 *)(D_004283AC + 0xC)) = queue_file_read_by_id(0x1081C, 0, 1);
    *((s32 *)(D_004283AC + 0x98)) = 0;
    new_var2 = ((s8 *)D_004283AC) + 0x108;
    *((s32 *)(D_004283AC + 0xF8)) = 2;
    *((s32 *)new_var2) = 6;
    new_var = ((s8 *)D_004283AC) + 0x138;
    *((s32 *)(D_004283AC + 0x128)) = 3;
    *((s32 *)new_var) = 7;
    *((s32 *)(D_004283AC + 0xC8)) = 8;
    part = (s32 *)(D_004283AC + 0xD8);
    *part = -1;
    {
        s32 v = *part;
        func_00271520(2, v, 7, 3);
    }
    *((s32 *)(D_004283AC + 0x164)) = 1;
    *((s32 *)(D_004283AC + 0x1C4)) = 1;
}
