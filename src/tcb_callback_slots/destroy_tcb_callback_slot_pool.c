#include "m2c_prelude.h"

M2C_UNK free_00124B28();
M2C_UNK release_pool_block();
M2C_UNK retire_tcb_records_by_masks();
extern s32 D_00428138;
extern s32 D_0042813C;
extern u8 *D_00428140;
extern u8 *D_00428144;
extern u8 *D_00428148;
extern u8 *D_0042814C;
extern u8 *D_00428150;
extern u8 *D_00428154;

void destroy_tcb_callback_slot_pool(void)
{
    s32 i;
    u8 *p;
    if (D_00428138 > 0) {
        for (i = 0, p = D_00428154; i < D_00428138; i++, p += 0x5C) {
            if (*(s32 *)(p + 0xC) != 0) {
                retire_tcb_records_by_masks(*(s32 *)(p + 0x14), *(s32 *)(p + 0x18), 1);
            }
        }
        if (D_0042813C == 0) {
            free_00124B28(D_00428140);
            free_00124B28(D_00428144);
            free_00124B28(D_00428148);
            free_00124B28(D_0042814C);
            free_00124B28(D_00428150);
            for (i = 0, p = D_00428154; i < D_00428138; i++, p += 0x5C) {
                free_00124B28(*(u8 **)(p + 0x58));
            }
            free_00124B28(D_00428154);
        } else {
            release_pool_block(D_00428140);
            release_pool_block(D_00428144);
            release_pool_block(D_00428148);
            release_pool_block(D_0042814C);
            release_pool_block(D_00428150);
            for (i = 0, p = D_00428154; i < D_00428138; i++, p += 0x5C) {
                release_pool_block(*(u8 **)(p + 0x58));
            }
            release_pool_block(D_00428154);
        }
        D_00428138 = 0;
        D_0042813C = 0;
    }
}
