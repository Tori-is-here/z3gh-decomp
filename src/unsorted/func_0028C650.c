#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct { s32 id, unkm4, unk0, unk4, unk8, unkC, unk10, unk14, unk18; s16 unk1C; } PlaybackConfig;

s32 create_sofdec_playback_slot(PlaybackConfig *);
extern s32 D_0042795C;
extern void func_0028C4E0();

void func_0028C650(void *arg0)
{
    PlaybackConfig config;
    config.id = 0x11;
    config.unkm4 = -1;
    config.unk0 = 1;
    config.unk4 = 0x100000;
    config.unk8 = 0xE0;
    config.unkC = 0xE0;
    config.unk10 = 3;
    config.unk14 = -1;
    config.unk18 = D_0042795C;
    config.unk1C = 0x60;
    *((s32 *)(((u8 *)arg0) + 0x30)) = create_sofdec_playback_slot(&config);
    set_task_callback(arg0, func_0028C4E0);
}
