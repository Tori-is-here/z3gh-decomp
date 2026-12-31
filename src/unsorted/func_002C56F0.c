#include "m2c_prelude.h"

typedef struct Costumes {
    s32 value_00;
    s32 value_01;
    s32 value_02;
    s32 value_03;
    s32 value_04;
    s32 value_05;
    s32 value_06;
    s32 value_07;
    s32 value_08;
    s32 value_09;
    s32 value_10;
    s32 value_11;
    s32 value_12;
    s32 value_13;
    s32 value_14;
    s32 value_15;
    s32 value_16;
    s32 value_17;
    s32 value_18;
    s32 value_19;
    s32 value_20;
    s32 value_21;
    s32 value_22;
    s32 value_23;
    s32 value_24;
    s32 value_25;
    s32 value_26;
    s32 value_27;
    s32 value_28;
    s32 value_29;
    s32 value_30;
    s32 value_31;
    s32 value_32;
    s32 value_33;
    s32 value_34;
    s32 value_35;
} Costumes;

typedef struct Setup {
    s8 character, costume, damage, model;
    s8 level;
    s8 spent[7];
    s32 score;
    s32 pending_score;
    Costumes *costumes;
    s32 rewards[7];
} Setup;

typedef struct Light {
    u8 unknown_00[0x10];
    f32 direction[3];
} Light;

typedef struct Direction {
    f32 x, y, z, w;
} Direction;

typedef struct Menu {
    void *files[6];
    u8 unknown_018[0x240];
    void *resources;
    u8 *model;
    u8 unknown_260[0x1C];
    s32 is_active;
    s32 has_costumes;
    s32 mode;
    s32 character, costume, damage, model_number;
    s32 level;
    s32 spent[7];
    s32 minimum[7];
    s32 score;
    s32 pending_score;
    s32 rewards[7];
    Costumes costumes;
    u8 unknown_388[0x98];
    s32 percentage;
    u8 unknown_424[0x18C];
} Menu;

extern Menu *g_mode_reset_word_004284DC;
extern const char D_00426580[];
extern Light D_0040EB40[];
extern u16 D_0040EF90[];
extern s32 D_0040E5C0[];
extern s8 D_0046A5B1[];
extern void release_pool_block(void *);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset(void *, s32, u32);
extern void release_character_resource_context(void *);
extern void set_render_source_vector(Direction *);
extern void func_002BD930(void);
extern void func_002A4B30(u8 *);
extern s32 func_002B0170(s32);
extern u8 *func_002A5070(s32, s32, s32, s32, s32, s32, s32);
extern void *queue_file_read_by_id(s32, u8 *, s32);
extern void func_00300520(void);

static inline void copy_costumes(Costumes *to, Costumes *from)
{
    to->value_00 = from->value_00;
    to->value_01 = from->value_01;
    to->value_02 = from->value_02;
    to->value_03 = from->value_03;
    to->value_04 = from->value_04;
    to->value_05 = from->value_05;
    to->value_06 = from->value_06;
    to->value_07 = from->value_07;
    to->value_08 = from->value_08;
    to->value_09 = from->value_09;
    to->value_10 = from->value_10;
    to->value_11 = from->value_11;
    to->value_12 = from->value_12;
    to->value_13 = from->value_13;
    to->value_14 = from->value_14;
    to->value_15 = from->value_15;
    to->value_16 = from->value_16;
    to->value_17 = from->value_17;
    to->value_18 = from->value_18;
    to->value_19 = from->value_19;
    to->value_20 = from->value_20;
    to->value_21 = from->value_21;
    to->value_22 = from->value_22;
    to->value_23 = from->value_23;
    to->value_24 = from->value_24;
    to->value_25 = from->value_25;
    to->value_26 = from->value_26;
    to->value_27 = from->value_27;
    to->value_28 = from->value_28;
    to->value_29 = from->value_29;
    to->value_30 = from->value_30;
    to->value_31 = from->value_31;
    to->value_32 = from->value_32;
    to->value_33 = from->value_33;
    to->value_34 = from->value_34;
    to->value_35 = from->value_35;
}

static inline void set_light(s32 number)
{
    Light *light = &D_0040EB40[number];
    Direction direction = {0};

    direction.x = light->direction[0];
    direction.y = light->direction[1];
    direction.z = light->direction[2];
    set_render_source_vector(&direction);
}

static inline void load_model(Setup *setup)
{
    s8 character;

    if (g_mode_reset_word_004284DC->model != NULL)
        func_002A4B30(g_mode_reset_word_004284DC->model);
    character = setup->costume;
    g_mode_reset_word_004284DC->model = func_002A5070(func_002B0170(character), setup->model, setup->damage,
                                                      4, D_0040E5C0[character], -1, 0xF0A);
}

void func_002C56F0(Setup *setup, s32 mode)
{
    if (g_mode_reset_word_004284DC != NULL)
        release_pool_block(g_mode_reset_word_004284DC);
    g_mode_reset_word_004284DC = allocate_pool_block(sizeof(Menu), 0, D_00426580, 650);
    memset(g_mode_reset_word_004284DC, 0, sizeof(Menu));
    g_mode_reset_word_004284DC->mode = mode;
    g_mode_reset_word_004284DC->is_active = 1;
    g_mode_reset_word_004284DC->character = setup->character;
    g_mode_reset_word_004284DC->costume = setup->costume;
    g_mode_reset_word_004284DC->damage = setup->damage;
    g_mode_reset_word_004284DC->model_number = setup->model;
    g_mode_reset_word_004284DC->level = setup->level;
    g_mode_reset_word_004284DC->spent[0] = setup->spent[0];
    g_mode_reset_word_004284DC->minimum[0] = setup->spent[0];
    g_mode_reset_word_004284DC->spent[1] = setup->spent[1];
    g_mode_reset_word_004284DC->minimum[1] = setup->spent[1];
    g_mode_reset_word_004284DC->spent[2] = setup->spent[2];
    g_mode_reset_word_004284DC->minimum[2] = setup->spent[2];
    g_mode_reset_word_004284DC->spent[3] = setup->spent[3];
    g_mode_reset_word_004284DC->minimum[3] = setup->spent[3];
    g_mode_reset_word_004284DC->spent[4] = setup->spent[4];
    g_mode_reset_word_004284DC->minimum[4] = setup->spent[4];
    g_mode_reset_word_004284DC->spent[5] = setup->spent[5];
    g_mode_reset_word_004284DC->minimum[5] = setup->spent[5];
    g_mode_reset_word_004284DC->spent[6] = setup->spent[6];
    g_mode_reset_word_004284DC->minimum[6] = setup->spent[6];
    g_mode_reset_word_004284DC->score = setup->score;
    g_mode_reset_word_004284DC->pending_score = setup->pending_score;
    g_mode_reset_word_004284DC->percentage = 100;
    if (setup->costumes != NULL) {
        s32 i;
        s32 bonus = 0;
        s32 *reward = setup->rewards;

        copy_costumes(&g_mode_reset_word_004284DC->costumes, setup->costumes);
        g_mode_reset_word_004284DC->has_costumes = 1;

        for (i = 0; i < 7; i++, reward++) {
            switch (*reward) {
            case 453:
                bonus += 10;
                continue;
            case 454:
                bonus += 25;
                continue;
            case 455:
                bonus += 50;
                continue;
            case 456:
                bonus += 100;
                continue;
            case -1:
                goto done;
            }
        }
    done:
        g_mode_reset_word_004284DC->percentage +=
            bonus * (D_0040EF90[g_mode_reset_word_004284DC->minimum[5]] + 100) / 100;
    }
    g_mode_reset_word_004284DC->rewards[0] = setup->rewards[0];
    g_mode_reset_word_004284DC->rewards[1] = setup->rewards[1];
    g_mode_reset_word_004284DC->rewards[2] = setup->rewards[2];
    g_mode_reset_word_004284DC->rewards[3] = setup->rewards[3];
    g_mode_reset_word_004284DC->rewards[4] = setup->rewards[4];
    g_mode_reset_word_004284DC->rewards[5] = setup->rewards[5];
    g_mode_reset_word_004284DC->rewards[6] = setup->rewards[6];
    if (g_mode_reset_word_004284DC->resources != NULL)
        release_character_resource_context(g_mode_reset_word_004284DC->resources);
    set_light(g_mode_reset_word_004284DC->costume);
    func_002BD930();
    if (D_0046A5B1[0] != 6 || g_mode_reset_word_004284DC->has_costumes)
        func_00300520();
    load_model(setup);
    if (g_mode_reset_word_004284DC->has_costumes) {
        g_mode_reset_word_004284DC->files[2] = queue_file_read_by_id(0x107A9, NULL, 1);
        g_mode_reset_word_004284DC->files[3] = queue_file_read_by_id(0x107AA, NULL, 1);
        g_mode_reset_word_004284DC->files[4] = queue_file_read_by_id(0x107B1, NULL, 1);
        g_mode_reset_word_004284DC->files[5] = queue_file_read_by_id(0x107B2, NULL, 1);
    }
    g_mode_reset_word_004284DC->files[0] = queue_file_read_by_id(0x107B5, NULL, 1);
    g_mode_reset_word_004284DC->files[1] = queue_file_read_by_id(0x107B6, NULL, 1);
}
