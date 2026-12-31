#include "m2c_prelude.h"

typedef struct {
    u8 unknown_00[2];
    u8 strength;
    u8 on;
} EventResult;

typedef struct {
    u8 unknown_0000[0x13A4];
    s16 selector;
    u8 unknown_13A6[0xC8A];
} Character;

typedef struct {
    u8 unknown_0000[0x830];
    Character characters[4];
    u8 unknown_88F0[0x28];
    s32 character_count;
} RenderData;

extern RenderData *g_render_data_base;

extern void dispatch_animation_event_selector_query(EventResult *result, s32 selector, s32);
extern void func_001B19A0(EventResult *result, s32 index);
extern void func_0021C140(s32, s32, s32);
extern void func_00320A60(s32 index, u8 on);
extern void func_00320B50(s32 index, u8 strength);

static inline void send_event(void *data)
{
    Character *character = data;
    EventResult result;
    s32 selector;
    s32 i;

    if (character->selector > -1) {
    dispatch_animation_event_selector_query(&result, character->selector, 0);
    selector = character->selector;
    if (selector == -1) {
        for (i = 0; i < 2; i++) {
            func_001B19A0(&result, i);
        }
    } else {
        func_00320B50(selector, result.strength);
        func_00320A60(selector, result.on);
    }
    }
}

void func_001B1880(void)
{
    RenderData *render = g_render_data_base;
    s32 i;

    for (i = 0; i < render->character_count; i++) {
        send_event(&render->characters[i]);
    }
    func_0021C140(0, -1, 0);
}
