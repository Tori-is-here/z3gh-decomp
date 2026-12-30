#include "m2c_prelude.h"

typedef struct { s32 slot; f32 t; s32 pad8; } Sub;
typedef struct { u8 pad[0x1C]; s32 x1c; u8 pad2[0x10]; Sub s; } Obj;

void func_00319AB0(Sub *);
void destroy_sofdec_playback_slot(s32);
s32 query_sofdec_playback_state(s32);
void stop_sofdec_playback_slot(s32);
extern f32 D_0042803C;

extern s32 D_0042857C;
extern s32 D_00428584;
extern void prepare_dual_context_records();
void func_00319FD0(Obj *arg0)
{
    Sub *s = &arg0->s;
    func_00319AB0(s);
    prepare_dual_context_records(2);
    s->t += D_0042803C;
    switch (query_sofdec_playback_state(D_0042857C)) {
    case 1:

    case 2:
        return;
    }

    if (D_0042857C >= 0) {
        stop_sofdec_playback_slot(D_0042857C);
        destroy_sofdec_playback_slot(D_0042857C);
        D_0042857C = -1;
        D_00428584 = 1;
    }
    arg0->x1c = 0;
}
