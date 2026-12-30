#include "m2c_prelude.h"

M2C_UNK func_002ED7D0();
M2C_UNK func_002C84C0();
M2C_UNK func_002BCA70();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern void *D_0042838C;
extern s32 D_00543B90[];

extern void func_002BD700();
void func_00272570(void)
{
    s32 i;
    s32 offset;
    s32 count;
    s32 *work;
    s32 request;
    void *block;
    func_002C84C0(*((s32 *)(((u8 *)D_0042838C) + 0x20)));
    func_002BD700();
    func_002ED7D0();
    func_002BCA70();
    retire_tcb_records_by_masks(0x200, 1, 0);
    i = 0;
    offset = 0;
    do {
        request = *((s32 *)(((u8 *)D_0042838C) + offset));
        if (((void *)request) != 0) {
            release_file_request(request, 0);
        }
        offset += 4;
        i++;
    } while (i < 3);
    count = 0;
    if (0 < D_00543B90[0]) {
        work = D_00543B90;
        do {
            release_file_work_reference(work[1]);
            count++;
            work++;
        } while (count < D_00543B90[0]);
    }
    block = *((void **)(((u8 *)D_0042838C) + 0x270));
    if (block != 0) {
        release_pool_block(block);
    }
    release_pool_block(D_0042838C);
    D_0042838C = 0;
}
