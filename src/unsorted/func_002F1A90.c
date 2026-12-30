#include "m2c_prelude.h"

typedef struct { f32 a; f32 b; } Sub;
typedef struct { u8 pad[0x1C]; void (*fn)(); u8 pad2[0x10]; Sub s; } Obj;

void func_002F0DE0(Sub *arg0, f32 arg1);
extern f32 D_0042803C;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern void func_002F1950();
extern void func_002F19E0();

static inline void setfn(Obj *o, void (*f)())
{
  o->fn = (f == 0) ? 0 : f;
}

void func_002F1A90(Obj *arg0)
{
    Sub *s = &arg0->s;
    f32 t = (50.0f - arg0->s.b) / 50.0f;
    func_002F0DE0(s, t);
    if ((*D_0058664E | *D_00586706) & 8) {
        s->b = 50.0f * t;
        setfn(arg0, func_002F1950);
        return;
    }
    s->b = s->b - D_0042803C;
    if (s->b >= 0.0f) {
        return;
    }
    s->b = 120.0f;
    setfn(arg0, func_002F19E0);
}
