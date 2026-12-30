#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderIconRecord RenderIconRecord;
typedef struct { s8 active; u8 reserved[3]; RenderRecordNode *icon, *glyph[3]; RenderIconRecord *tiles[8]; } DrawRow;
typedef struct { s8 active,icon,gh2,number; u8 misc[0x16]; s16 tile[8]; } Entry;
typedef struct { u8 reserved[0x1C]; void **glyphs; } MenuAssets;
typedef struct { u8 reserved[8];MenuAssets *assets;u8 *resource; } Renderer;
extern Renderer *D_00428574;

typedef struct { u8 prefix[0x10]; s16 count,selected,top; u8 gap[0x52]; DrawRow rows[8]; u8 gh20[4]; } MenuList;
extern u8 *D_004282F8;extern s32 D_004282FC,D_00428300,D_00427EB8;
extern void set_resource_translation_context(u8 *,s32);
extern void func_00317BD0(void *);
extern RenderRecordNode *acquire_render_record_node(void *,f32);
extern void func_00316D70(const void *,DrawRow *,const Entry *);
/* Entries start after all eight physical rows, and scroll independently of that array. */
void func_003179E0(MenuList *menu)
{
    s16 first = menu->top;
    Renderer *renderer = D_00428574;
    const Entry *entry = (const Entry *)(((const u8 *)menu) + first * sizeof(Entry) + sizeof(*menu));
    u8 *context = renderer->resource;
    DrawRow *row;
    s32 i;
    s16 ones;
    u8 *row_cursor;
    s16 tens;
    D_004282F8 = context;
    D_00428300 = 0x4000;
    D_004282FC = 0;
    set_resource_translation_context(context, 0x4000);
    D_00427EB8 = 0;
    i = 0;
    row_cursor = (u8 *)menu;
    for (; i < 8; ++i) {
        row = (DrawRow *)(row_cursor + 0x6C);
        if (menu->top + i >= menu->count) {
            row->active = -1;
        } else {
            row->active = 0;
            func_00317BD0(row);
            if (entry->active) {
                s32 number = entry->number;
                s32 icon_id = entry->icon + 15;
                tens = number / 10;
                ones = number - tens * 10;
                row->icon = acquire_render_record_node(renderer->assets->glyphs[icon_id], 0.0f);
                row->glyph[0] = acquire_render_record_node(renderer->assets->glyphs[115], 0.0f);
                if (tens)
                    row->glyph[1] = acquire_render_record_node(renderer->assets->glyphs[122 + tens], 0.0f);
                else
                    row->glyph[1] = 0;
                row->glyph[2] = acquire_render_record_node(renderer->assets->glyphs[122 + ones], 0.0f);
                func_00316D70(menu, row, entry);
            }
        }
        row_cursor += sizeof(DrawRow);
        ++entry;
    }
}
