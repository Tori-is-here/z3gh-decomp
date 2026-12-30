#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct CharacterCollisionSpacing CharacterCollisionSpacing;
typedef struct CharacterCollisionSpacing_BB4 CharacterCollisionSpacing_BB4;

/* 0x1a08 bytes; used by 2 functions; e.g. arg:001C4C10:arg0, arg:001E4CE0:arg0 */
struct CharacterCollisionSpacing {
    u8 pad_0[0x84];
    f32 unk_84; /* 0x84 */
    u8 pad_88[0xc];
    f32 unk_94; /* 0x94 */
    u8 pad_98[0xb1c];
    CharacterCollisionSpacing_BB4 * unk_BB4; /* 0xbb4 */
    u8 pad_BB8[0xf4];
    s16 unk_CAC; /* 0xcac */
    u8 pad_CAE[0x6a6];
    s8 * unk_1354; /* 0x1354 */
    u8 pad_1358[0x6ac];
    f32 unk_1A04; /* 0x1a04 */
};

M2C_UNK scale_normalize_xyz_copy_and_return_length();
extern u8 *D_00428160;

void shift_character_animation_pair_along_direction(CharacterCollisionSpacing *arg0, s32 arg1, f32 fparg0)
{
    struct {
        unsigned int x;
        unsigned int y;
        unsigned int z;
        unsigned int w;
    } sp20;
    u8 *temp_a0;
    s8 *temp_v1;
    if (!(fparg0 <= 0.0f)) {
        if (arg1 == 0) {
            {
                u8 *vu_ptr0 = arg0->unk_1354 + 0x80;
                vu_subtract(&sp20, vu_ptr0, &arg0->pad_0[0x80]);
            }
        } else {
            {
                u8 *vu_ptr0 = &sp20;
                vu_copy(vu_ptr0, (void *)arg1);
            }
        }
        sp20.y = 0;
        scale_normalize_xyz_copy_and_return_length(&sp20, &sp20);
        temp_a0 = &arg0->pad_0[0x40];
        temp_v1 = (temp_v1 = &sp20);
        {
            u8 *vu_ptr0;
            vu_subtract(temp_a0, temp_a0, temp_v1);
        }
        temp_v1 = arg0->unk_1354 + 0x40;
        temp_a0 = &sp20;
        {
            u8 *vu_ptr0;
            vu_add(temp_v1, temp_v1, temp_a0);
        }
        *(D_00428160 + 0x8AF0) = 1;
    }
}
