#include "m2c_prelude.h"

void func_002F1360(void *a, f32 b);
s32 query_sofdec_playback_state(s32);
extern f32 D_0042803C;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern void func_002F2070();

typedef struct { s32 x0; f32 f4; s32 i8; s32 iC; } Sub;

extern void prepare_dual_context_records();
void func_002F2120(u8 *arg0)
{
    Sub *s = (Sub *)(arg0 + 0x30);
    func_002F1360(s, 1.0f);
    prepare_dual_context_records(2);
    s->f4 = s->f4 - D_0042803C;
    if ((D_0058664E[0] | D_00586706[0]) & 8) {
        *(&s->f4) = 50.0f;
        s->i8 = 1;
        *((void **)(arg0 + 0x1C)) = (func_002F2070 == 0) ? (0) : (func_002F2070);
        return;
    }
    if (query_sofdec_playback_state(s->iC) != 3 && s->f4 > 0.0f) {
        return;
    }
    *((void **)(arg0 + 0x1C)) = (func_002F2070 == 0) ? (0) : (func_002F2070);
}
