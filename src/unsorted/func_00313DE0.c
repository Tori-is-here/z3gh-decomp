#include "m2c_prelude.h"
#include "task_callback.h"

void func_00313190(void *);
void func_00313460(void *);
void sample_render_track_c_from_segment_chain(s32, f32 *, s32, f32);
void func_00313B50();
extern f32 D_0042803C;

typedef struct { void **p0; u8 pad[0x30]; f32 f34; f32 f38; s32 i3c; f32 f40; } S;

static inline int dec(S *s, f32 lim)
{
  s->f40 = s->f40 - D_0042803C;
  return s->f40 <= lim;
}

void func_00313DE0(u8 *arg0)
{
    f32 v[8];
    S *s = *((S **)(arg0 + 0x30));
    func_00313190(s);
    s->f40 = s->f40 - D_0042803C;
    if (s->f40 > 0.0f) {
        return;
    }
    sample_render_track_c_from_segment_chain(*((s32 *)(((u8 *)s->p0[7]) + 0x24)), v, -1, 0.0f);
    s->f34 = v[0];
    s->f38 = v[1];
    s->i3c = 0x42700000;
    func_00313460(s);
    *((TaskCallback *)(arg0 + 0x1C)) = checked_callback(func_00313B50);
}
