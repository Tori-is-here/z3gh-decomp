#include "m2c_prelude.h"

typedef struct Actor { u8 unknown_0000[0x2030]; } Actor;
typedef struct Scene { u8 unknown_0000[0x7E6]; s16 fade_mode; u8 unknown_07E8[0xC]; s32 unknown_07F4; u8 unknown_07F8[0x38]; Actor actors[4]; u8 unknown_88F0[0x48]; s32 unknown_8938; u8 unknown_893C[0x10]; s32 unknown_894C; s32 unknown_8950; u8 unknown_8954[0x18C]; s32 unknown_8AE0; } Scene;
typedef struct Arguments { Actor *first; Actor *second; s32 unknown_08; s32 unknown_0C; void (*started)(); void (*stopped)(); } Arguments;
extern Scene *g_render_data_base;
extern void func_001B27B0();
extern void func_001B26F0();
extern void dispatch_character_action_callback(s32, Arguments *);
extern void dispatch_character_audio_fade_mode(s32);
void func_001B0F70(void)
{
    Scene *scene = g_render_data_base;
    Arguments arguments;
    scene->unknown_8938 = 0;
    scene->unknown_894C = 0;
    scene->unknown_8950 = 0;
    arguments.first = &scene->actors[0];
    arguments.second = &scene->actors[1];
    arguments.unknown_08 = scene->unknown_8AE0;
    arguments.unknown_0C = scene->unknown_07F4;
    arguments.started = func_001B27B0;
    arguments.stopped = func_001B26F0;
    dispatch_character_action_callback(4, &arguments);
    dispatch_character_audio_fade_mode(scene->fade_mode);
}
