#include "m2c_prelude.h"

M2C_UNK func_00263E60();
M2C_UNK func_002BD930();
M2C_UNK func_003118A0();
M2C_UNK func_00311980();
s32 queue_file_read_by_id();
extern s128 D_004120C0[];
extern u8 *g_mode_reset_word_0042855C;

typedef struct { s32 id[44]; } ResourceIds;
void func_00312B10(void)
{
    ResourceIds ids;
    u8 *work;
    s32 i;
    s32 *id;
    func_00311980();
    func_003118A0();
    func_002BD930();
    func_00263E60();
    work = g_mode_reset_word_0042855C;
    ids = *((ResourceIds *)D_004120C0);
    i = 0;
    id = ids.id;
    do {
        *((s32 *)(work + 0x28)) = queue_file_read_by_id(*id, 0, 1);
        id++;
        i++;
        work += 4;
    } while (i < 0x2C);
}
