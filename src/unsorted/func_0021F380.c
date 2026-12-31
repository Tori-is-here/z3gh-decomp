#include "m2c_prelude.h"

typedef struct Move {
    s16 unknown_00;
    s16 id;
} Move;

typedef struct Setup {
    u8 unknown_00[0x10];
    s16 character;
    u8 unknown_12[2];
    s16 costume;
    u8 unknown_16[0xE];
    s32 unknown_24, unknown_28, unknown_2C, unknown_30;
    s16 count;
    s16 moves[13];
} Setup;

typedef struct Slot {
    s16 character;
    s16 costume;
    s32 unknown_04, unknown_08, unknown_0C, unknown_10;
    u8 unknown_14[8];
    Move moves[0x71];
} Slot;

typedef struct Panel {
    u32 flags;
    u8 unknown_04[0x4A];
    s16 unknown_4E;
    u8 unknown_50[8];
    s16 unknown_58;
    s16 unknown_5A;
} Panel;

typedef struct Mode {
    s16 kind;
    f32 time;
} Mode;

typedef struct Header {
    u8 unknown_00[0x14];
    void **roots;
} Header;

typedef struct Work {
    u8 unknown_000[0x780];
    f32 time;
    u8 unknown_784[0x79C];
    s8 order[0x10];
    Setup setups[4];
    Mode mode;
    u8 unknown_1078[0x6C];
    u8 *archive;
    u8 *extra;
    u8 *textures;
    void *extra_textures;
    Header *header;
    void *extra_other;
} Work;

typedef struct File {
    u8 unknown_00[0x54];
    void *data;
} File;

typedef struct FileTarget {
    s32 unknown_00;
    s32 unknown_04;
    void **target;
} FileTarget;

typedef struct EntryTarget {
    s32 index;
    void **target;
} EntryTarget;

extern Work *D_00427A04;
extern s32 D_004960BC[], D_004960C0[];
extern f32 D_00428280, D_00428284;
extern File *D_00428288[1];
extern File *D_00428290;
extern FileTarget D_00421AA0[];
extern EntryTarget D_00421AB0[];
extern u32 D_00428270;
extern s32 D_00428274;
extern void *D_0042827C;
extern s32 D_00421A60[];
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void *memset(void *, s32, u32);
extern void *memcpy(void *, const void *, u32);
extern void release_file_request(File *, s32);
extern s32 dispatch_registered_resource_format(void *);
extern void *get_resource_header_entry(u8 *, s32);
extern void push_render_state_record(void *);
extern void load_default_render_state_record(void *);
extern void set_resource_translation_context(u8 *, s32);
extern void *build_render_node_from_source(void *, f32);
extern void func_0023E560(void);
extern void func_00244400(void);
extern void func_0025EB50(void);
extern void func_002D5C10(void);
extern void func_002F3C00(void);
extern void pop_render_state_record(void);

static inline Panel *get_panel(Work *work, s32 index)
{
    return index == -1 ? 0 : (Panel *)((u8 *)work + index * 0x1E0 + 0x110);
}

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void set_center(f32 x, f32 y)
{
    D_00428280 = x;
    D_00428284 = y;
}

static inline s32 is_kind_two(void)
{
    return D_00427A04->mode.kind == 2 ? 1 : 0;
}

static inline void create_node(void)
{
    Work *work = D_00427A04;

    if (work->mode.time != -2.0f) {
        use_textures(work->textures, 0x4000000);
        if (work->mode.time != -1.0f)
            D_0042827C = build_render_node_from_source(work->header->roots[is_kind_two()], 0.0f);
        else
            D_0042827C = build_render_node_from_source(work->header->roots[is_kind_two()], 1000.0f);
    }
}

static inline void start_mode(Mode *mode)
{
    /* The self-assignment changes nothing here, but the original's registers
     * only come out with it. */
    mode = mode;
    D_00428270 = 0x80000000;
    D_00428274 = D_00421A60[mode->kind];
    push_render_state_record(0);
    load_default_render_state_record(0);
    D_00427A04->time = mode->time;
}

void func_0021F380(void)
{
    s32 n;
    s32 k;
    Panel *panel;
    Work *work = D_00427A04;
    s32 i;
    Setup *setup;
    s32 is_special = 0;
    Slot *slot;
    s32 j;

    set_center((f32)D_004960BC[0], (f32)D_004960C0[0]);
    for (i = 0; i < 4; i++) {
        setup = &D_00427A04->setups[i];
        slot = (Slot *)((u8 *)D_00427A04 + i * 0x1E0);
        panel = get_panel(D_00427A04, i);
        work->order[i] = i;
        memset(slot, 0, 0x1E0);
        slot->character = setup->character;
        slot->unknown_08 = setup->unknown_24;
        slot->unknown_04 = setup->unknown_28;
        slot->unknown_10 = setup->unknown_2C;
        slot->unknown_0C = setup->unknown_30;
        slot->costume = setup->costume;
        slot->moves[0].unknown_00 = setup->count;
        for (j = 0; j < slot->moves[0].unknown_00; j++) {
            slot->moves[j].id = setup->moves[j];
            if (slot->moves[j].id == 0x19C)
                is_special = 1;
        }
        panel->unknown_58 = 100;
        panel->unknown_5A = 100;
        panel->unknown_4E = -2;
    }
    if (is_special == 1) {
        for (i = 0; i < 4; i++)
            get_panel(D_00427A04, i)->flags |= 0x800;
    }
    memcpy((u8 *)work + 0x790, work, 0x790);
    for (k = 0; k < 1; k++) {
        if (D_00428288[k] != 0) {
            *D_00421AA0[k].target = D_00428288[k]->data;
            D_00428288[k]->data = 0;
            release_file_request(D_00428288[k], 0);
            D_00428288[k] = 0;
            dispatch_registered_resource_format(*D_00421AA0[k].target);
        }
    }
    for (n = 0; n < 13; n++) {
        void *entry = get_resource_header_entry(work->archive, D_00421AB0[n].index);
        void **target = D_00421AB0[n].target;

        *target = entry;
        dispatch_registered_resource_format(*target);
    }
    if (D_00428290 != 0) {
        work->extra = D_00428290->data;
        D_00428290->data = 0;
        release_file_request(D_00428290, 0);
        dispatch_registered_resource_format(work->extra);
        work->extra_other = get_resource_header_entry(work->extra, 0);
        work->extra_textures = get_resource_header_entry(work->extra, 1);
        if (work->extra_other != 0)
            dispatch_registered_resource_format(work->extra_other);
        if (work->extra_textures != 0)
            dispatch_registered_resource_format(work->extra_textures);
        D_00428290 = 0;
    }
    start_mode(&work->mode);
    create_node();
    func_0023E560();
    func_00244400();
    func_0025EB50();
    func_002D5C10();
    func_002F3C00();
    pop_render_state_record();
}
