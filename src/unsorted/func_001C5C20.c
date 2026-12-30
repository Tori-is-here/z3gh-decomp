#include "m2c_prelude.h"
#include "vu_inline.h"
extern f32 normalize_vector3_in_place(void *);
extern f32 dot_product_xyz(const void *, const void *);
extern void scale_vector4(f32, void *, const void *);
s32 func_001C5C20(u8 *character, u8 *other, f32 *position)
{
    s32 result = 0;
    f32 difference[4];
    f32 direction[4];

    switch (*(s16 *)(character + 0xCAC)) {
    case 0x12:
    case 0x21:
    case 0x22:
        result++;
    case 0:
    case 1:
    case 9:
    case 0xB:
    case 2:
    case 3:
        result++;
    case 4:
    case 0xD:
    case 0xE:
        vu_copy(position, character + 0x40);
        position[1] = *(f32 *)(character + 0x84);
        break;
    case 5:
    case 6:
    case 0x19:
    case 0x1A:
        result++;
    case 0xF:
        vu_subtract(difference, other + 0x80, character + 0x90);
        difference[1] = 0.0f;
        vu_subtract(direction, character + 0x90, character + 0x50);
        direction[1] = 0.0f;
        normalize_vector3_in_place(difference);
        scale_vector4(dot_product_xyz(difference, direction), position, difference);
        vu_add(position, position, character + 0x50);
        position[1] = *(f32 *)(character + 0x94);
        break;
    case 7:
    case 8:
    case 0x14:
    case 0x28:
        result++;
    default:
        vu_copy(position, character + 0x80);
        break;
    }
    return result;
}
