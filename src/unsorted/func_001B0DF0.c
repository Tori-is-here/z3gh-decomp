#include "m2c_prelude.h"

typedef struct {
    void *first;
    void *second;
    s32 collision_state;
    s32 unknown_0C;
    void (*update)(void);
    void (*finish)(void);
} ActionRequest;

typedef struct {
    u8 unknown_0000[0xCBD];
    u8 unknown_0CBD;
    u8 unknown_0CBE[0x1372];
} Character;

typedef struct {
    u8 unknown_0000[0x830];
    Character characters[2];
    u8 unknown_4890[0x40A8];
    s32 unknown_8938;
    u8 unknown_893C[0x10];
    s32 unknown_894C;
    s32 unknown_8950;
    u8 unknown_8954[0x30];
    s16 unknown_8984;
    u8 unknown_8986[2];
    s16 unknown_8988;
} RenderData;

extern RenderData *g_render_data_base;
extern void (*const D_0041F958[])(void);

extern void dispatch_character_action_callback(s32 action, ActionRequest *request);
extern void func_001B2660(void);
extern void func_001B26C0(void);
extern s32 get_collision_state_word_001FC9A0(void);

void func_001B0DF0(void)
{
    RenderData *render = g_render_data_base;
    ActionRequest request;

    render->unknown_8938 = 1;
    render->unknown_894C = 0;
    render->unknown_8950 = 0;
    render->characters[0].unknown_0CBD = 1;
    render->characters[1].unknown_0CBD = 1;
    request.first = &render->characters[0];
    request.second = &render->characters[1];
    request.collision_state = get_collision_state_word_001FC9A0();
    request.unknown_0C = 8;
    request.update = func_001B26C0;
    request.finish = func_001B2660;
    dispatch_character_action_callback(4, &request);
    if (render->unknown_8988 < 0) {
        render->unknown_8984 = 0;
        D_0041F958[0]();
    }
}
