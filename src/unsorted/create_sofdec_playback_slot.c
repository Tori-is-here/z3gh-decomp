#include "m2c_prelude.h"
typedef struct Player Player;
typedef struct Parameters {
    s32 type;
    s32 buffer_count;
    s32 unknown_08;
    s32 unknown_0C;
    s32 width;
    s32 height;
    s32 unknown_18;
    void *image;
    s32 unknown_20;
    u16 unknown_24;
} Parameters;
typedef struct PlayerSettings {
    s32 unknown_00;
    s32 unknown_04;
    s32 width;
    s32 height;
    s32 unknown_10;
    s32 unknown_14;
    void *work;
    s32 work_size;
    s32 type;
    s32 buffer_count;
    s32 unknown_28[2];
} PlayerSettings;
typedef struct Slot {
    Player *player;
    void *work;
    void *image;
    s32 unknown_0C;
    s32 unknown_10;
    s8 unknown_14;
    s8 owns_image;
    s32 unknown_18;
    u8 unknown_1C[0x1C];
    s64 unknown_38;
    u8 unknown_40[0x4C];
    s8 path[0x84];
} Slot;
extern s8 D_00427E88;
extern s8 D_00427F98[4];
extern s32 D_00427F9C;
extern Slot sofdec_playback_slots[];
extern const char D_00416B70[];
extern void *memset(void *, s32, u32);
extern s32 func_001830A8(PlayerSettings *);
extern Player *func_00183FE0(PlayerSettings *);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void release_pool_block(void *);
s32 create_sofdec_playback_slot(Parameters *parameters)
{
    PlayerSettings settings;
    Slot *slot;
    s32 number;

    if (D_00427F9C <= 0)
        return -1;
    number = D_00427F98[--D_00427F9C];
    slot = &sofdec_playback_slots[number];
    memset(&settings, 0, sizeof(settings));
    settings.type = parameters->type;
    settings.unknown_00 = parameters->unknown_08;
    settings.unknown_04 = parameters->unknown_0C;
    settings.width = parameters->width;
    switch (parameters->type) {
    case 0x21:
    case 0x101:
        settings.height = parameters->height * 2;
        settings.buffer_count = 2;
        break;
    case 0x41:
    case 0x31:
    case 0:
        settings.height = parameters->height;
        settings.buffer_count = 1;
        break;
    default:
        settings.height = parameters->height;
        settings.buffer_count = 2;
        break;
    }
    if (parameters->buffer_count != -1)
        settings.buffer_count = parameters->buffer_count;
    settings.unknown_10 = parameters->unknown_18;
    settings.unknown_14 = D_00427E88;
    settings.work_size = func_001830A8(&settings);
    settings.work = allocate_pool_block(settings.work_size, 0, D_00416B70, 0x10B);
    slot->player = func_00183FE0(&settings);
    if (slot->player == 0) {
        release_pool_block(settings.work);
        D_00427F98[D_00427F9C] = number;
        D_00427F9C++;
        return -2;
    }
    slot->work = settings.work;
    slot->image = parameters->image;
    if (slot->image == (void *)-1) {
        slot->image = allocate_pool_block(parameters->width * parameters->height * 4, 0, D_00416B70, 0x118);
        slot->owns_image = 1;
    } else {
        slot->owns_image = 0;
    }
    slot->unknown_0C = parameters->unknown_20;
    slot->unknown_14 = 0;
    slot->unknown_10 = parameters->unknown_24;
    slot->unknown_38 = 0;
    slot->path[0] = 0;
    slot->unknown_18 = -1;
    return number;
}
