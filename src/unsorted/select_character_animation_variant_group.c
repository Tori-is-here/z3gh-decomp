#include "m2c_prelude.h"

typedef struct Slot { u8 unknown_00[0x14]; } Slot;
typedef struct Header { u8 unknown_00[0xD4]; s16 kind; } Header;
typedef struct Animation { u8 unknown_0000[0xBA4]; s32 number; u8 unknown_0BA8[0x1150]; u8 *slots; s32 state; s32 unknown_1D00; s8 variants[8]; u8 unknown_1D0C[0x2D0]; s8 loaded[8]; } Animation;
extern s8 D_00420A78[3][4];
extern u32 advance_pseudorandom_state(s32);
extern void *memset(void *, s32, u32);
s32 select_character_animation_variant_group(u8 *character)
{
    Animation *animation = *(Animation **)(character + 0x1354);
    s8 used[3];
    s32 i;
    s32 j;
    s32 k;
    s32 group;
    s32 left;

    memset(used, 0, 3);
    if (animation->state == 0x23) {
        if (animation->number > 0 && animation->number < 4)
            used[animation->number - 1] = 1;
    } else {
        for (i = 0; i < 8; i++) {
            s32 variant = animation->variants[i];

            if (variant != -1 && (((Header *)(animation->slots + i * 0x14))->kind == 0 || animation->loaded[i])) {
                for (j = 0; j < 3; j++) {
                    if (!used[j]) {
                        for (k = 0; k < 4; k++) {
                            if (variant == D_00420A78[j][k])
                                used[j] = 1;
                        }
                    }
                }
            }
        }
    }
    left = advance_pseudorandom_state(0x20) / 10 % 3;
    group = -1;
    do {
        group = (group + 1) % 3;
        while (used[group])
            group = (group + 1) % 3;
    } while (--left >= 0);
    return group + 1;
}
