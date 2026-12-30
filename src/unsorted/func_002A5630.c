#include "m2c_prelude.h"

typedef struct Large { u8 unknown_00[0x14]; s32 step; u8 unknown_18[0xC8]; } Large;
typedef struct Middle { u8 unknown_00[0x14]; s32 step; u8 unknown_18[8]; } Middle;
typedef struct Small { u8 unknown_00[0x18]; s32 step; u8 unknown_1C[0x10]; } Small;
typedef struct Scene { s32 unknown_00; s32 large_count; s32 middle_count; s32 small_count; u8 unknown_10[0x20]; s32 index; u8 unknown_34[0x14]; Large **large; Middle **middle; Small **small; } Scene;
extern Scene *D_0042847C;
s32 func_002A5630(void)
{
    Scene *scene = D_0042847C;
    s32 index = scene->index;
    s32 i;
    for (i = 0; i < scene->large_count; i++) {
        if (scene->large[index][i].step < 3)
            return 1;
    }
    for (i = 1; i < scene->middle_count; i++) {
        if (scene->middle[index][i].step < 3)
            return 1;
    }
    for (i = 0; i < scene->small_count; i++) {
        if (scene->small[index][i].step < 3)
            return 1;
    }
    return 0;
}
