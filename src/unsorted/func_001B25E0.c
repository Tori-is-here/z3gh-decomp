#include "m2c_prelude.h"

typedef struct Scene { u8 unknown_0000[0x8960]; f32 left; f32 right; } Scene;
extern Scene *g_render_data_base;
void func_001B25E0(s32 is_forced, f32 left, f32 right)
{
    Scene *scene = g_render_data_base;
    if (!is_forced) {
        left = scene->left > left ? scene->left : left;
        right = scene->right > right ? scene->right : right;
    }
    scene->left = left;
    scene->right = right;
}
