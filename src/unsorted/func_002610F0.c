#include "m2c_prelude.h"
M2C_UNK func_00210C20();
M2C_UNK func_00210CA0();
void retire_tcb_record(unsigned int);
extern s8 D_00428074;
extern u8 *D_00428160;

typedef struct { u8 pad[0x8974]; s32 slots[2]; } BattleSlots;
static inline s32 battle_held(void) { if (D_00428160 != 0) return *(s32 *) ((u8 *) D_00428160 + 0x892C); return 0; }
static inline f32 frame_step(void) { if (D_00428160 != 0) { return *(f32 *) ((u8 *) D_00428160 + 0x8930); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
void func_002610F0(u8 *arg0)
{
    f32 *p = (f32 *)(arg0 + 0x30);
    s32 a;
    if (battle_held())
        return;
    if (p[2] != -1.0f) {
        p[1] += frame_step();
        if (!(p[1] < p[2]))
            retire_tcb_record((unsigned int)arg0);
    }
    a = ((s32 *)p)[4][(s32 *)(D_00428160 + 0x8974)];
    if (((s32 *)p)[6] == 1) {
        func_00210C20(((s32 *)p)[0], a + ((s32 *)p)[6] * 0x680 + 0x650, ((s32 *)p)[5]);
    } else {
        func_00210CA0(((s32 *)p)[0], a, ((s32 *)p)[5]);
    }
}
