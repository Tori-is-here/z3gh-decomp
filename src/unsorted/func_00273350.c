#include "m2c_prelude.h"

void func_002838E0(void);
void func_002BC660();
void func_002BC950(s32, s32, s32, s32, s32);
u8 *allocate_pool_block(s32, u32, const char *, s32);
void *memset_00125858(void *,s32,u32);
void *queue_file_read_by_id(u32, void *, s32);
void release_pool_block(void *);
extern const char D_00422A58[];
extern u8 *D_00428394;
extern s8 D_004283B4;
extern u8 D_00543C90[];
extern u8 D_00544570[];

extern void func_0031C640();
void func_00273350(s32 profile_index)
{
    u8 *request;
    s32 name;
    s32 profile_offset;
    if (D_00428394 != 0) {
        release_pool_block(D_00428394);
    }
    D_00428394 = allocate_pool_block(0x58, 0, D_00422A58, 0x3F);
    memset_00125858(D_00428394, 0, 0x58);
    func_0031C640();
    D_004283B4 = profile_index;
    func_002838E0();
    profile_offset = profile_index * 0xD6C0u;
    name = (u32)(D_00543C90 + profile_offset + 0xD45D);
    func_002BC950(0x3010, name, profile_index, 0x11404000, 1);
    func_002BC660(0, 2, 0, name);
    *((s32 *)(D_00428394 + 0x20)) = profile_index;
    *((s32 *)(D_00428394 + 0x24)) = *((s16 *)(D_00544570 + profile_offset));
    request = queue_file_read_by_id(0x107B9, 0, 1);
    *((u8 **)D_00428394) = request;
    request = queue_file_read_by_id(0x107BA, 0, 1);
    *((u8 **)(D_00428394 + 4)) = request;
    *((s32 *)(D_00428394 + 0x28)) = 0;
}
