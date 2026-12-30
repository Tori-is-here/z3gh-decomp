#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct { s32 id, unkm4, unk0, unk4, unk8, unkC, unk10, unk14, unk18; s16 unk1C; } SofdecParams;

s32 create_sofdec_playback_slot(SofdecParams *);
extern s32 D_0042795C;
extern void func_002EF0C0();

void func_002EF230(void *arg0)
{
    SofdecParams params;
    params.id = 0x11;
    params.unkm4 = -1;
    params.unk0 = 1;
    params.unk4 = 0x100000;
    params.unk8 = 0xE0;
    params.unkC = 0xE0;
    params.unk10 = 3;
    params.unk14 = -1;
    params.unk18 = D_0042795C;
    params.unk1C = 0x60;
    *((s32 *)(0x30 + ((s8 *)arg0))) = create_sofdec_playback_slot(&params);
    set_task_callback(arg0, func_002EF0C0);
}
