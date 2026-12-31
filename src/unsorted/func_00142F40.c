#include "m2c_prelude.h"

typedef struct PlayerSettings {
    f32 frame_rate;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10[4];
} PlayerSettings;
typedef struct Slot {
    s32 in_use;
    u8 unknown_004[0x10C];
} Slot;
extern s8 D_00427F98[1];
extern s32 D_00427F9C;
extern s8 D_00428074;
extern Slot sofdec_playback_slots[];
extern void *memset(void *, s32, u32);
extern void func_00185D20(PlayerSettings *);

void func_00142F40(void)
{
    PlayerSettings settings;
    s32 i;

    memset(&settings, 0, sizeof(settings));
    if (D_00428074 != 3)
        settings.frame_rate = 59.94f;
    else
        settings.frame_rate = 50.0f;
    settings.unknown_04 = 1;
    settings.unknown_08 = 1;
    settings.unknown_0C = 0;
    func_00185D20(&settings);
    for (i = 0; i <= 0; i++) {
        sofdec_playback_slots[i].in_use = 0;
        D_00427F98[i] = i;
    }
    D_00427F9C = 1;
}
