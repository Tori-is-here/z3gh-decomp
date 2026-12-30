#include "m2c_prelude.h"

s32 queue_file_read_by_id();
extern u8 D_00541920[0x1000];

s32 func_0023A410(void *arg0)
{
    typedef struct {
        struct {
            u8 p[0x20];
            s16 v;
            u8 q[0x2E];
        } e[4];
        u8 pad[0x10];
        s16 count;
    } Set;
    Set *set = arg0;
    u8 *var_s2;
    u8 *var_s3;
    s32 var_s0;
    s32 var_v0;
    var_v0 = 0;
    for (var_s0 = 0; var_s0 < set->count; var_s0 += 1) {
        var_s3 = D_00541920 + var_s0 * 0xc0;
        var_s2 = ((u8 *)arg0) + var_s0 * 0x50;
        var_v0 = queue_file_read_by_id(0x1C3, 0, 1);
        *((s32 *)var_s3) = var_v0;
        *(var_s3 + 0x14) = *((s16 *)(var_s2 + 0x20));
    }

    return var_v0;
}
