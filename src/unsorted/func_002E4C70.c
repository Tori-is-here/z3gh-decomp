#include "m2c_prelude.h"

typedef struct Sprite Sprite;

typedef struct Scene {
    u8 unknown_000[0x14];
    void *resource;
    u8 unknown_018[0xCC];
    Sprite *highlights[8];
    u8 unknown_104[0x2A8];
    s32 port;
} Scene;

typedef struct Controls {
    s8 mode;
    s8 vibration;
    s8 buttons[8];
} Controls;

typedef struct Save {
    u8 unknown_00000[0x2BAD2];
    Controls controls[2];
    u8 unknown_2BAE6[8];
    Controls custom[2];
} Save;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

extern Scene *g_mode_reset_word_00428500;
extern Save D_0046A5B0;
extern Pad D_0058664C[], D_0058664E[], D_005866AE[];
extern const s8 D_0040FD50[];
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_render_record_value(Sprite *, s32, f32);
extern void push_render_state_record(s32);
extern void set_resource_translation_context(void *, s32);
extern void advance_render_animation_node(Sprite *, f32);
extern void pop_render_state_record(void);
extern void collect_render_queue_records(Sprite *);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline Controls *get_custom(Save *save, s32 port)
{
    return &save->custom[port];
}

static inline s32 find_action(s8 action)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_0040FD50[i] == action)
            return i;
    }
    return 0;
}

static inline void previous_action(s32 port, s32 button)
{
    Controls *controls = &D_0046A5B0.controls[port];
    s32 index = find_action(controls->buttons[button]) - 1;

    if (index < 0)
        index = 9;
    controls->buttons[button] = D_0040FD50[index];
    get_custom(&D_0046A5B0, port)->buttons[button] = controls->buttons[button];
}

static inline void next_action(s32 port, s32 button)
{
    Controls *controls = &D_0046A5B0.controls[port];
    s32 index = find_action(controls->buttons[button]) + 1;

    if (index >= 10)
        index = 0;
    controls->buttons[button] = D_0040FD50[index];
    get_custom(&D_0046A5B0, port)->buttons[button] = controls->buttons[button];
}

void func_002E4C70(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    s32 port = scene->port;
    Sprite *sprite = 0;
    s32 pressed = D_0058664E[port].buttons | D_005866AE[port].buttons;
    s32 held = D_0058664C[port].buttons;

    if (held & 0x400) {
        if (pressed & 0x80)
            previous_action(port, 2);
        else if (pressed & 0x20)
            next_action(port, 2);
        sprite = scene->highlights[1];
    } else if (held & 0x100) {
        if (pressed & 0x80)
            previous_action(port, 0);
        else if (pressed & 0x20)
            next_action(port, 0);
        sprite = scene->highlights[0];
    } else if (held & 0x800) {
        if (pressed & 0x80)
            previous_action(port, 3);
        else if (pressed & 0x20)
            next_action(port, 3);
        sprite = scene->highlights[3];
    } else if (held & 0x200) {
        if (pressed & 0x80)
            previous_action(port, 1);
        else if (pressed & 0x20)
            next_action(port, 1);
        sprite = scene->highlights[2];
    } else if (held & 0x8000) {
        if (pressed & 0x80)
            previous_action(port, 7);
        else if (pressed & 0x20)
            next_action(port, 7);
        sprite = scene->highlights[7];
    } else if (held & 0x1000) {
        if (pressed & 0x80)
            previous_action(port, 4);
        else if (pressed & 0x20)
            next_action(port, 4);
        sprite = scene->highlights[4];
    } else if (held & 0x2000) {
        if (pressed & 0x80)
            previous_action(port, 5);
        else if (pressed & 0x20)
            next_action(port, 5);
        sprite = scene->highlights[5];
    } else if (held & 0x4000) {
        if (pressed & 0x80)
            previous_action(port, 6);
        else if (pressed & 0x20)
            next_action(port, 6);
        sprite = scene->highlights[6];
    }
    if (sprite) {
        set_render_record_value(sprite, 1, 0.0f);
        push_render_state_record(0);
        push_render_state_record(0);
        use_textures(scene->resource, 0);
        advance_render_animation_node(sprite, 1.0f);
        pop_render_state_record();
        collect_render_queue_records(sprite);
        pop_render_state_record();
    }
}
