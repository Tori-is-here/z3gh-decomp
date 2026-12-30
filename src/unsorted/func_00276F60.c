#include "m2c_prelude.h"

typedef struct Work { void *requests[3]; u8 unknown_00C[0x38]; s32 player; u8 unknown_048[0xC]; u8 *data; u8 unknown_058[0x768]; } Work;
extern Work *D_004283A0[2];
extern Work *D_0042839C;
extern u8 D_00543C90[][0xD6C0];
extern const char D_00422AE0[];
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *queue_file_read_by_id(s32, u8 *, s32);
void func_00276F60(s32 player)
{
    if (D_004283A0[player] != 0)
        return;
    {
        D_004283A0[player] = allocate_pool_block(sizeof(Work), 0, D_00422AE0, 0xAB);
        memset(D_0042839C = D_004283A0[player], 0, sizeof(Work));
        D_0042839C->player = player;
        D_0042839C->requests[0] = queue_file_read_by_id(0x107BD, 0, 1);
        D_0042839C->requests[1] = queue_file_read_by_id((player + 0x7BE) | 0x10000, 0, 1);
        D_0042839C->requests[2] = queue_file_read_by_id(0x10A67, 0, 1);
        D_0042839C->data = &D_00543C90[player][0xD45D];
    }
}
