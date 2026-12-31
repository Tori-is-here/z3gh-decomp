#include "m2c_prelude.h"
#include "vector4.h"

typedef struct Player {
    Vector4 position;
    s32 character;
    s32 unknown_14;
    s16 unknown_18;
    s16 unknown_1A;
    s16 unknown_1C;
    s16 unknown_1E;
    s32 unknown_20;
    s32 health;
    s32 max_health;
    s32 unknown_2C;
    s32 unknown_30;
    s32 unknown_34[7];
} Player;
typedef struct Settings {
    struct {
        f32 x, y, z, w;
    } center;
    Player players[4];
    s16 unknown_150;
    s16 mode;
    s16 unknown_154;
    s16 unknown_156;
    s16 unknown_158;
    s16 unknown_15A;
    s32 time;
    s32 time_limit;
    s32 unknown_164;
    s16 unknown_168;
    s16 unknown_16A;
    s16 unknown_16C;
    s16 unknown_16E;
    s16 unknown_170;
} Settings;
extern Settings D_0057E670;
extern s16 D_0049609C[];
extern void *memcpy(void *, const void *, u32);

void func_002F2EC0(void)
{
    Settings *settings_out;
    Settings settings = {
        {0.0f, 0.0f, 0.0f, 1.0f},
        {{{{-15.0f, 0.0f, 0.0f, 1.0f}}, 0, 0, 8, 0, 0, 1, 0, 3000, 3000, -1, 7000},
         {{{15.0f, 0.0f, 0.0f, 1.0f}}, 40, 0, 8, 1, 0, 1, 0, 3000, 3000, -1, 7000}},
        0, 3, 0, 0, 0, 0,
        -2, -1, -1,
        0, 0, 0, 0, 0
    };

    settings_out = (void *)&D_0057E670;
    memcpy(settings_out, &settings, sizeof(settings));
    settings_out->mode = 5;
    settings_out->time = D_0049609C[0] > 0 ? D_0049609C[0] * 60 : -1;
    settings_out->time_limit = -1;
}
