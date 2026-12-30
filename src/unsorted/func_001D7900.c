#include "m2c_prelude.h"

typedef struct { f32 a; s32 b; s32 c; s32 d; } S;
M2C_UNK insert_character_state_record_by_unsigned_key();
M2C_UNK retire_tcb_record();
extern s32 D_00420A88[];
extern u8 *D_00428160;

void func_001D7900(u8 *arg0)
{
    S s;
    u8 *p;
    s32 v;
    s32 rec;
    f32 t;
    p = arg0 + 0x30;
    v = D_00420A88[*((s32 *)(arg0 + 0x3C))];
    rec = *((s32 *)(arg0 + 0x30));
    t = 0.85f * (1.0f - *((f32 *)(arg0 + 0x34)) / *((f32 *)(p + 0x8)));
    s.c = v;
    s.b = 0x3000;
    s.d = v;
    s.a = t;
    insert_character_state_record_by_unsigned_key(rec, &s, rec);
    if (*((s32 *)(D_00428160 + 0x892C)) == 0) {
        *((f32 *)(p + 4)) = *((f32 *)(p + 4)) + *((f32 *)(D_00428160 + 0x8930));
        t = *((f32 *)(p + 4));
        if (!(t < *((f32 *)(p + 8)))) {
            retire_tcb_record(arg0);
        }
    }
}
