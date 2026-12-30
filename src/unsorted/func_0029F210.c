#include "m2c_prelude.h"

M2C_UNK func_002A0CE0();
M2C_UNK func_002BD700();
M2C_UNK func_002C7D60();
M2C_UNK collect_render_node_graph();
M2C_UNK memset_00125858();
M2C_UNK release_character_resource_context();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK retire_tcb_records_by_masks();
M2C_UNK thunk_FUN_002976C0();
extern u8 D_0055EC10[];
extern u8 D_0055ECC4[];
extern s32 D_0055ECC8[];

void func_0029F210(void)
{
    s32 i;
    u8 *q;
    u8 *p;
    s32 j;
    u8 *a;
    retire_tcb_records_by_masks(2, 0x20000, 0);
    p = D_0055EC10;
    i = 0;
    do {
        a = (u8 *)(*((s32 *)p));
        if (a != 0) {
            release_file_request(a, 0);
        }
        a = (u8 *)(*((s32 *)(p + 0x28)));
        if (a != 0) {
            release_file_work_reference(a);
        }
        i++;
        p += 4;
    } while (i < 10);
    q = D_0055EC10;
    j = 0;
    do {
        a = (u8 *)(*((s32 *)(q + 0x94)));
        if (a != 0) {
            collect_render_node_graph(a, 1);
        }
        j++;
        q += 4;
    } while (j < 7);
    if (D_0055ECC8[0] != 0) {
        release_character_resource_context(D_0055ECC8[0]);
    }
    func_002C7D60();
    memset_00125858(D_0055EC10, 0, D_0055ECC4 - D_0055EC10);
    D_0055ECC8[0] = 0;
    func_002A0CE0();
    thunk_FUN_002976C0();
    func_002BD700();
}
