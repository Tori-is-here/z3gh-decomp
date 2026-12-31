#include "m2c_prelude.h"

typedef struct Text {
    f32 x, y, z, w;
    f32 color[4];
    u8 unknown_20[0x10];
    s32 flags;
    u8 unknown_34[8];
    s8 icon;
    u8 unknown_3D[3];
} Text;

typedef struct Style {
    f32 color[4];
    u8 unknown_10[8];
    s32 flags;
    f32 x, y;
    u8 unknown_24[12];
} Style;

typedef struct Skill Skill;

typedef struct Profile {
    u8 unknown_00[0x4E];
    s16 kind;
    u8 unknown_50[0x10];
    Skill *skills[16];
    u8 unknown_A0[6];
    u16 flags;
} Profile;

typedef struct Hand {
    u8 unknown_00[0x46];
    s16 banks[32];
    s16 numbers[32];
} Hand;

typedef struct Bank {
    u8 unknown_00[0x1C];
    void **timelines;
} Bank;

typedef struct Runtime {
    u8 unknown_0000[0x10D2];
    s16 mode;
    u8 unknown_10D4[0x1C];
    void *textures;
    u8 unknown_10F4[4];
    Bank *bank;
    u8 unknown_10FC[0x50];
    void *fonts[2];
} Runtime;

extern Runtime *D_00427A04;
extern u8 *g_render_data_base;
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void *memset(void *, s32, u32);
extern s32 func_0021E7B0(s32);
extern s32 func_0021EA20(s32);
extern Profile *func_0021EA50(s32);
extern Hand *func_0021EA70(s32);
extern void func_0023EE80(s32);
extern s32 func_002582D0(s32, s32);
extern f32 func_00258520(void *, Text *);
extern f32 func_0031ECC0(void *, Skill *, Style *);
extern void func_0031EED0(void *, Skill **, Style *);
extern void prepare_and_render_timeline_record(void *, f32);
extern void set_resource_translation_context(void *, s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline s32 count_players(void)
{
    return *(s32 *)(g_render_data_base + 0x8918);
}

void func_0023EF70(void)
{
    Runtime *runtime = D_00427A04;
    s32 i;

    if (!func_0021E7B0(0x80000000))
        return;
    if (runtime->mode != 0 && runtime->mode != 2)
        return;
    use_textures(runtime->textures, 0x4001000);
    prepare_and_render_timeline_record(runtime->bank->timelines[46], 0.0f);
    for (i = 0; i < count_players(); i++) {
        Hand *hand = func_0021EA70(func_0021EA20(i));
        Profile *profile = func_0021EA50(func_0021EA20(i));
        f32 x;

        if (i & 1)
            x = 323.0f;
        else
            x = 23.0f;
        if (profile->kind == -2) {
            Text text;
            f32 offset;
            s32 count = 0;
            s32 j;

            memset(&text, 0, sizeof(text));
            text.x = x;
            text.y = 404.0f;
            text.z = 0.0f;
            text.w = 1.0f;
            text.color[0] = 1.0f;
            text.color[1] = 1.0f;
            text.color[2] = 1.0f;
            text.color[3] = 1.0f;
            offset = 0.0f;
            for (j = 0; j < 32; j++) {
                text.icon = func_002582D0(hand->banks[j], hand->numbers[j]);
                if (text.icon != -1)
                    count++;
            }
            if (count <= 10) {
                for (j = 0; j < 32; j++) {
                    text.x = x + offset;
                    text.icon = func_002582D0(hand->banks[j], hand->numbers[j]);
                    if (text.icon != -1) {
                        text.flags = 0x10000;
                        offset += func_00258520(runtime->fonts[i], &text);
                    }
                }
            } else {
                text.y += 12.0f;
                count = 0;
                for (j = 0; j < 32; j++) {
                    text.x = x + offset;
                    text.icon = func_002582D0(hand->banks[j], hand->numbers[j]);
                    if (text.icon != -1) {
                        if (count < 10)
                            text.flags = 0x10004;
                        else
                            text.flags = 0x10000;
                        offset += func_00258520(runtime->fonts[i], &text);
                        count++;
                        if (count == 10)
                            offset = 0.0f;
                    }
                }
            }
        } else if (profile->kind == -1) {
            Style style;
            f32 offset;
            s32 count = 0;
            s32 j;

            memset(&style, 0, sizeof(style));
            if (profile->flags & 1)
                count = 2;
            for (j = 0; j < 16; j++) {
                if (profile->skills[j] == NULL)
                    break;
                count++;
            }
            style.color[0] = 1.0f;
            style.color[1] = 1.0f;
            style.color[2] = 1.0f;
            style.color[3] = 1.0f;
            style.x = x;
            if (count <= 10) {
                offset = 0.0f;
                if (profile->flags & 1) {
                    Text text;

                    memset(&text, 0, sizeof(text));
                    text.x = x;
                    text.y = 404.0f;
                    text.z = 0.0f;
                    text.w = 1.0f;
                    text.color[0] = 1.0f;
                    text.color[1] = 1.0f;
                    text.color[2] = 1.0f;
                    text.color[3] = 1.0f;
                    text.icon = func_002582D0(1, 0);
                    offset += func_00258520(runtime->fonts[i], &text);
                    text.x += offset;
                    offset += func_00258520(runtime->fonts[i], &text);
                }
                style.x = x + offset;
                style.y = 404.0f;
                func_0031EED0(runtime->fonts[i], profile->skills, &style);
            } else {
                style.y = 416.0f;
                offset = 0.0f;
                count = 0;
                if (profile->flags & 1) {
                    Text text;

                    memset(&text, 0, sizeof(text));
                    text.x = x;
                    text.y = 416.0f;
                    text.z = 0.0f;
                    text.w = 1.0f;
                    text.color[0] = 1.0f;
                    text.color[1] = 1.0f;
                    text.color[2] = 1.0f;
                    text.color[3] = 1.0f;
                    text.icon = func_002582D0(1, 0);
                    text.flags = 4;
                    offset += func_00258520(runtime->fonts[i], &text);
                    text.x += offset;
                    offset += func_00258520(runtime->fonts[i], &text);
                    count = 2;
                }
                for (j = 0; j < 16; j++) {
                    style.x = x + offset;
                    if (profile->skills[j] == NULL)
                        break;
                    if (count < 10)
                        style.flags = 4;
                    else
                        style.flags = 0;
                    offset += func_0031ECC0(runtime->fonts[i], profile->skills[j], &style);
                    count++;
                    if (count == 10)
                        offset = 0.0f;
                }
            }
        } else {
            func_0023EE80(i);
        }
    }
}
