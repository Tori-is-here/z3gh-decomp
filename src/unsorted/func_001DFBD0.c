#include "m2c_prelude.h"

#define F(o) (*(f32 *)(character + (o)))
#define B(o) (*(s8 *)(character + (o)))
typedef struct Skills { u8 unknown_00[0x34]; s16 count; s16 ids[11]; s16 unknown_4C; } Skills;
typedef struct Step { s16 action; u8 unknown_02[18]; } Step;
typedef struct Sequence { u8 unknown_00[0xD4]; Step steps[8]; } Sequence;
typedef struct Metadata { u8 unknown_00[0x15]; u8 kind; u8 unknown_16[18]; } Metadata;
extern Metadata g_character_action_metadata_records[];
extern void *memset(void *, s32, u32);
typedef struct Character { u8 unknown_0000[0x1FBC]; s8 others; s8 counts[31]; s8 flags[8]; } Character;
#define C ((Character *)character)
#define SKILLS (*(Skills **)(character + 0x1CF4))
void func_001DFBD0(u8 *character)
{
    s32 i;
    s32 j;
    memset(character + 0x1FDC, 0, 8);
    memset(character + 0x1FBD, 0, 0x1F);
    *(s16 *)(character + 0x1FEC) = 0;
    F(0x1FB4) = 1.0f;
    F(0x1FB8) = SKILLS->unknown_4C;
    B(0x1FBC) = 0;
    for (i = 0; i < SKILLS->count; i++) {
        s32 id = SKILLS->ids[i];
        if (id > 0) {
            Metadata *record = &g_character_action_metadata_records[id];
            if (record->kind < 100) {
                C->counts[record->kind]++;
                switch (record->kind) {
                case 0:
                    break;
                case 6:
                case 11:
                case 7:
                    C->counts[record->kind] = 1;
                    break;
                case 30:
                    B(0x1FDB) = 1;
                    B(0x1FC3) = 1;
                    B(0x1FC8) = 1;
                    B(0x1FC4) = 1;
                    break;
                default:
                    B(0x1FBC)++;
                    break;
                }
            } else {
                *(s16 *)(character + 0x1FEC) = id;
                B(0x1FBC)++;
            }
        }
    }
    if (B(0x1FDB) > 0) {
        for (i = 0; i < 8; i++)
            C->flags[i] = 1;
    } else {
    s32 slot;
    s32 j;
    B(0x1FDC) = 1;
    for (slot = 1; slot < 8; slot++) {
        Step *step;
        s32 j;
        step = &(*(Sequence **)(character + 0x1CF8))->steps[slot];
        for (j = 0; j < SKILLS->count; j++) {
            s32 id = SKILLS->ids[j];
            if (id > 0 && id == step->action)
                *(s8 *)(character + slot + 0x1FDC) = 1;
        }
    }
    }
}
