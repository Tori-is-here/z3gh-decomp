#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Settings {
    u8 unknown_0000[0x80];
    u8 data[0x1190];
} Settings;

typedef struct Loader {
    u8 unknown_0000[0x11C0];
    u8 state[0x10];
    s32 kind;
} Loader;

typedef struct Work {
    u8 unknown_000[0xB4];
    Loader *settings;
    u8 unknown_0B8[0x5C];
    f32 unknown_114;
    s32 angle;
    s32 unknown_11C;
    f32 unknown_120;
    u8 unknown_124[0xC];
    Vector target;
    Vector offset;
    u8 unknown_150[0xCE0];
} Work;

extern Work D_0055EC10;
extern s8 D_004C6F10[];
extern Settings D_0049C020[];
extern void *memset(void *, s32, u32);
extern void clear_mode_runtime_word_002A0CD0(void), clear_mode_runtime_word_002966F0(void),
    func_002C7CC0(void), func_001F3460(void);
extern f32 length_xyz(const void *);
extern f32 atan2f(f32, f32);
extern void func_002B09B0(void *, s32);
extern void func_002B0390(void);

static inline void place_camera(void)
{
    Vector position = {0.0f, 15.0f, 50.0f, 1.0f};
    f32 length;

    D_0055EC10.target.x = 0.0f;
    D_0055EC10.target.y = 0.0f;
    D_0055EC10.target.z = length_xyz(&position);
    D_0055EC10.target.w = 0.0f;
    D_0055EC10.offset.x = 0.0f;
    D_0055EC10.offset.y = 0.0f;
    D_0055EC10.offset.z = 0.0f;
    D_0055EC10.offset.w = 1.0f;
    D_0055EC10.unknown_114 = 0.0f;
    D_0055EC10.angle = -(s32)(32768.0f * atan2f(position.y, position.z) / 3.141592f);
    D_0055EC10.unknown_120 = 0.0f;
}

void func_0029F5B0(s32 index)
{
    memset(&D_0055EC10, 0, sizeof(Work));
    clear_mode_runtime_word_002A0CD0();
    clear_mode_runtime_word_002966F0();
    func_002C7CC0();
    func_001F3460();
    D_004C6F10[0] = index;
    D_0055EC10.settings = (Loader *)D_0049C020[index].data;
    place_camera();
    func_002B09B0(D_0055EC10.settings->state, D_0055EC10.settings->kind);
    func_002B0390();
}
