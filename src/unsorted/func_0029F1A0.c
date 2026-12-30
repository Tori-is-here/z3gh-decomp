#include "m2c_prelude.h"

typedef struct SceneVectorOverride {
    u8 unknown_0000[0x11c0];
    f32 values[4];
    s32 mode;
} SceneVectorOverride;

extern u8 *D_0055ECC4[];

void func_0029F1A0(f32 *values, s32 mode)
{
    SceneVectorOverride *scene = (SceneVectorOverride *)D_0055ECC4[0];
    scene->values[0] = values[0];
    scene->values[1] = values[1];
    scene->values[2] = values[2];
    scene->values[3] = values[3];
    scene->mode = mode;
}
