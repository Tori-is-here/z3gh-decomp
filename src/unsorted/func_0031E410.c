#include "m2c_prelude.h"

typedef struct Glyph {
    s16 bank;
    s16 code;
    u8 unknown_04[8];
    u16 flags;
} Glyph;
typedef struct Entry {
    Glyph *glyphs[16];
    u16 mask;
    u16 speaker;
    u8 unknown_44[2];
    u16 flags;
    u16 group;
    u8 unknown_4A[6];
} Entry;
typedef struct Script {
    u8 unknown_00[8];
    u32 count;
    Entry *entries;
} Script;
extern s32 func_0031E1F0(Entry *, Entry *);
extern s32 func_002582D0(s32, s32);
void func_0031E410(Script *script)
{
    s32 j;
    s32 other;
    s32 i;

    for (i = 0; i < script->count; i++) {
        for (other = i + 1; other < script->count; other++) {
            if (!func_0031E1F0(&script->entries[i], &script->entries[other])) {
                Entry *entries = script->entries;

                if (entries[i].group == entries[other].group) {
                    if (entries[i].flags & 0x40) {
                        if (!(entries[other].flags & 0x40))
                            entries[other].flags |= 0x10;
                    } else if (entries[other].flags & 0x40) {
                        entries[i].flags |= 0x10;
                    }
                } else if (entries[i].speaker) {
                    if (!entries[other].speaker)
                        entries[i].flags |= 0x10;
                } else if (script->entries[other].speaker) {
                    entries[other].flags |= 0x10;
                }
            }
        }

        if (!(script->entries[i].flags & 0x10)) {
            if (i != script->count - 1) {
                for (other = 0; other <= 15 && script->entries[i].glyphs[other]; other++) {
                    if (script->entries[i].mask & (1 << other)) {
                        s32 is_same = 1;

                        for (j = 0; j < other; j++) {
                            Glyph *a = script->entries[i].glyphs[j];
                            Glyph *b = script->entries[i + 1].glyphs[j];

                            if (func_002582D0(a->bank, a->code) !=
                                func_002582D0(script->entries[i + 1].glyphs[j]->bank, b->code)) {
                                is_same = 0;
                                break;
                            }
                            if ((a->flags & 0x40) != (b->flags & 0x40)) {
                                is_same = 0;
                                break;
                            }
                        }

                        if (is_same) {
                            script->entries[i].flags |= 0x10;
                            break;
                        }
                    }
                }
            }
        }
    }
}
