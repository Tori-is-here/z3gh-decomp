#include "m2c_prelude.h"

extern void apply_masked_motion_matrix_offsets(void *, u32);

void apply_character_animation_constraint_transform(void *character_object, u32 selection_mask)
{
    u8 *object = character_object;
    apply_masked_motion_matrix_offsets(object + 0x650, selection_mask);
    if (selection_mask & 1) {
        u8 *dst = object + 0x80;
        u8 *src = object + 0x650;
        asm volatile {
            lqc2 vf1, 0(src)
            sqc2 vf1, 0(dst)
        }
        *((float *)(object + 0x84)) += *(*((float **)(object + 0xB94)));
        {
            u8 *position_dst = object + 0x60;
            u8 *matrix_src = object + 0x650;
            asm volatile {
                lqc2 vf1, 0(matrix_src)
                sqc2 vf1, 0(position_dst)
            }
        }
        if (!(*((s8 *)(object + 0x1ff9)))) {
            *((float *)(object + 0x64)) = *((float *)(object + 0x44));
            goto done;
        }
        *((float *)(object + 0x64)) = *((float *)(object + 0x44)) + *(*((float **)(object + 0xB94)));
    } else {
    done:
        return;
    }
}
