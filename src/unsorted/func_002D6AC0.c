#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK memset_00125858();
u8 *register_priority_ordered_record();
extern u8 D_00403CA0[];
extern u8 D_004269D0[];
extern u8 D_004269D8[];
extern s32 g_scene_resource_context_clear_target[];
extern s32 D_004D27D4[];
extern s32 D_004D27E0[];
extern void func_002D6430();
extern void func_002D6630();
extern void func_002D6770();
extern void func_002D68E0();

typedef struct {
    s8 pad_0[0x14];
    s32 unk_14;
} S_temp_s1;

void func_002D6AC0(void)
{
    u8 *temp_s2;
    S_temp_s1 *temp_s1;
    u8 *temp_s0;
    u8 *temp_v0;
    s32 i;
    s32 j;
    i = *D_004D27E0;
    j = *g_scene_resource_context_clear_target;
    temp_s2 = (u8 *)(*D_004D27D4 + i * 0x24);
    temp_s1 = (S_temp_s1 *)(i * 0x20 + (D_00403CA0 + j * 0x5C) + 0x1C);
    temp_v0 = register_priority_ordered_record(0x80000000, D_004269D0, *((s32 *)(temp_s2 + 0xC)),
                                               func_002D6430, func_002D6630);
    *((s32 *)(temp_v0 + 0x20)) = 0;
    *((s32 *)(temp_v0 + 0x20)) |= 0x10;
    *((s32 *)(temp_v0 + 0x20)) |= 0x200;
    temp_s0 = temp_v0 + 0x30;
    memset_00125858(temp_s0, 0, 0x40);
    *((s32 *)temp_s0) = temp_s1->unk_14;
    vu_clear(temp_s0 + 0x30);
    temp_v0 = register_priority_ordered_record(0x83000000, D_004269D8, *((s32 *)(temp_s2 + 0xC)) + 0x20,
                                               func_002D6770, func_002D68E0);
    *((s32 *)(temp_v0 + 0x20)) = 0;
    *((s32 *)(temp_v0 + 0x20)) |= 0x40;
    temp_s0 = temp_v0 + 0x30;
    memset_00125858(temp_s0, 0, 0x40);
    *((s32 *)temp_s0) = temp_s1->unk_14 + 0x10;
    vu_clear(temp_s0 + 0x30);
}
