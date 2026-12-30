#include "m2c_prelude.h"

typedef struct Slot { u8 unknown_00[0x70]; void *record; s32 unknown_74; s32 side; s32 unknown_7C; } Slot;
typedef struct Mode { Slot slots[2]; s16 unknown_100; s16 count; } Mode;
typedef struct Character { u8 unknown_0000[0xBA0]; s32 color; u8 unknown_0BA4[0x11E]; s8 side; u8 unknown_0CC3[0x1039]; s32 state; u8 unknown_1D00[0x330]; } Character;
typedef struct Battle { u8 unknown_0000[0x830]; Character characters[2]; } Battle;
typedef struct Status { u8 unknown_000[0x1A0]; s32 value; } Status;
typedef struct Stage { u8 unknown_000[0x348]; void *records[16]; } Stage;
extern Mode *D_00427A54;
extern Battle *g_render_data_base;
extern Status *D_00427A58;
extern Stage D_00542430;
extern char D_004222D0[], D_004222E0[];
extern void func_00246EA0(), func_00246D60();
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void *register_tcb(void (*)(), void (*)(), u32, u32, u32, const char *);
void func_00246430(void)
{
    s32 i;
    Character *character;

    for (i = 0; i < D_00427A54->count; i++) {
        Slot *slot = &D_00427A54->slots[i];
        Status *status = &D_00427A58[i];
        Character *character = &g_render_data_base->characters[i];

        if (character->state == 14 || character->state == 0x4A) {
            s32 color;
            void *resource;

            slot->side = character->side;
            color = character->color;
            if (color < 0 || color >= 2)
                color = 0;
            status->value = (s32)D_00542430.records[0];
            resource = D_00542430.records[(s32)(color ? (void *)13 : (void *)12)];
            slot->record = create_ordered_resource_record_with_children(resource, (u32)(i ? (void *)0x400080 : (void *)0x400040), 0);
        }
    }
    character = g_render_data_base->characters;
    if (character[0].state == 14 || character[0].state == 0x4A || character[1].state == 14 || character[1].state == 0x4A) {
        register_tcb(func_00246EA0, 0, 0x5800, 0x400, 0x20000, D_004222D0);
        register_tcb(func_00246D60, 0, 0x3700, 0x400, 0x20000, D_004222E0);
    }
}
