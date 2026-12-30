#include "m2c_prelude.h"

extern u8 *D_005403BC[];
extern M2C_UNK D_005403C0[];

typedef struct {
    u16 unk_0;
    u8 unk_2;
    u8 unk_3;
    s32 unk_4;
    s8 pad_8[0x14];
    u8 *unk_1C;
} S_node;

void find_minimum_animation_event_subscription_selector(u8 *arg0, s32 arg1)
{
    s32 temp_v1;
    S_node *node;
    u16 temp_a2;
    u16 var_t1;
    node = D_005403BC[0];
    var_t1 = 0xFFFF & 0xFFFF;
    for (; node != D_005403C0; node = node->unk_1C) {
        if (arg1 == -1 || !((temp_v1 = node->unk_4, temp_v1 != arg1))) {
        block_6:
            temp_a2 = node->unk_0;

            if (temp_a2 < (var_t1 & 0xFFFF)) {
                var_t1 = temp_a2;
                *(arg0 + 2) = node->unk_2;
                *(arg0 + 3) = node->unk_3;
            }
        } else {
            switch (temp_v1) {
            case -1:
                goto block_6;
            }
        }
    }

    *((u16 *)arg0) = var_t1;
}
