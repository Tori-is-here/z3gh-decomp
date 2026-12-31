#include "m2c_prelude.h"

typedef struct Scene {
    u8 unknown_000[0x368];
    void *left;
    void *right;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern void func_002C8490(void *, f32 *);
extern void func_002C84A0(void *, s64);

static inline void set_left(s32 value)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 position[4];

    position[0] = 415.0f;
    position[1] = 380.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;

    func_002C8490(scene->left, position);
    func_002C84A0(scene->left, value);
}

static inline void set_right(s32 value)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 position[4];

    position[0] = 445.0f;
    position[1] = 390.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;

    func_002C8490(scene->right, position);
    func_002C84A0(scene->right, value);
}

void func_002DB7C0(s32 index)
{
    s8 lines[37] = {0,  1, 2, 3, 4, 5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18,
                    19, 2, 3, 4, 5, 20, 21, 22, 23, 24, 25, 0,  1,  18, 19, 26, 27, 28};

    switch (index) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
        set_left(lines[index]);
        set_right(-1);
        break;
    case 20:
    case 21:
    case 22:
    case 23:
    case 30:
    case 31:
        set_left(-1);
        set_right(lines[index]);
        break;
    default:
        set_left(-1);
        set_right(-1);
        break;
    }
}
