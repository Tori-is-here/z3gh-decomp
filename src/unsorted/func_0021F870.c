#include "m2c_prelude.h"

typedef struct RankHeader {
    s32 count, mode;
    f32 width, extent;
} RankHeader;

typedef struct RankIcon {
    s32 kind, conditional, resource;
} RankIcon;

typedef struct RankTimelines {
    u8 unknown_00[0x1C];
    void **item;
} RankTimelines;

typedef struct RankArchive {
    u8 unknown_00[0x14];
    u32 offset_table, first_id;
} RankArchive;

typedef struct RankRuntime {
    u8 unknown_0000[0x1070];
    s16 page;
    u8 unknown_1072[0x50];
    s16 profile;
    u8 unknown_10C4[2];
    s16 bank;
    u8 unknown_10C8[0x9C];
    RankArchive *archive;
    RankTimelines *timelines;
} RankRuntime;

typedef struct RankSprite {
    u8 unknown_00[0x10];
    s16 width, height;
} RankSprite;

typedef struct RankRecord {
    u8 unknown_00[0x30];
    f32 left, top, right, bottom;
    u8 unknown_40[0x20];
} RankRecord;

#define ABS(x) ((x) < 0.0f ? -x : x)

extern RankRuntime *D_00427A04;
extern const RankHeader D_00408570[];
extern const RankIcon D_00408660[];
extern const s32 *const D_00408870[];
extern const RankHeader *D_00427A18[2];
extern const RankIcon **D_00427A20[2];
extern RankArchive *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(RankArchive *, s32);
extern void build_render_record_from_timeline(void *, RankRecord *, f32);
extern s32 func_0021EA90(s32);

static inline const RankHeader *find_rank_header(RankRuntime *runtime)
{
    return runtime->profile == -1 && !runtime->bank ? D_00408570 : &D_00427A18[runtime->bank][runtime->page];
}

static inline s32 is_default(RankRuntime *runtime) { return runtime->profile == -1 && !runtime->bank; }

static inline const RankIcon *find_rank_icons(RankRuntime *runtime)
{
    return is_default(runtime) ? D_00408660 : D_00427A20[runtime->bank][runtime->page];
}

static inline void use_archive(RankArchive *archive, s32 flags)
{
    D_004282F8 = archive;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(archive, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline RankSprite *get_sprite(RankArchive *archive, s32 id)
{
    s32 *offsets = (s32 *)(archive->offset_table + (u32)archive);

    return (RankSprite *)((u32)archive + offsets[id - archive->first_id]);
}

static inline RankSprite *look_up(const s32 *id, RankArchive *archive)
{
    s32 offset;
    s32 number = *id;
    s32 first = ((RankArchive *)(void *)archive)->first_id;

    offset = ((RankArchive *)(void *)archive)->offset_table;
    return (RankSprite *)((u32)archive + ((s32 *)(offset + (u32)archive))[number - first]);
}

void func_0021F870(f32 *width, f32 *height)
{
    RankRuntime *runtime = D_00427A04;
    const RankHeader *header;
    RankRecord record;
    s32 timeline;
    const RankIcon *icon;
    s32 i;
    f32 widest;
    f32 total_width;
    f32 total_height;
    f32 gaps;

    header = find_rank_header(runtime);
    icon = find_rank_icons(runtime);
    widest = 0.0f;
    if (runtime->page == 3 && runtime->profile != -1) {
        for (i = 0; i < 11; i++) {
            const s32 *id = D_00408870[i];

            if (id != NULL) {
                RankSprite *sprite = look_up(id, runtime->archive);

                if (sprite != NULL && sprite->width > widest)
                    widest = sprite->width;
            }
        }
        if (widest != 0.0f)
            *width = 50.0f + 2.0f * widest;
    } else {
        use_archive(runtime->archive, 0x4040000);
        switch (header->mode) {
        case 0:
            if (runtime->profile == -1)
                timeline = 7;
            else
                timeline = func_0021EA90(runtime->profile) == 0 ? 2 : 3;
            break;
        case 1:
            timeline = 4;
            break;
        case 2:
            timeline = 7;
            break;
        case 3:
            timeline = 5;
            break;
        case 4:
            timeline = 6;
            break;
        }
        build_render_record_from_timeline(runtime->timelines->item[timeline], &record, 0.0f);
        total_height = ABS(record.bottom - record.top);
        total_width = ((f32)(ABS(record.right - record.left)));
        for (i = 0; i < header->count; i++) {
            RankSprite *sprite;

            if (icon[i].conditional == 1 && runtime->profile == -1)
                sprite = get_sprite(runtime->archive, 9);
            else
                sprite = get_sprite(runtime->archive, icon[i].resource);
            if (sprite != NULL && sprite->width > total_width)
                total_width = sprite->width;
            if (sprite != NULL)
                total_height += sprite->height;
        }
        total_height += 40.0f + 8.0f * (header->count - 1);
        *width = 30.0f + total_width;
        *height = total_height;
    }
}
