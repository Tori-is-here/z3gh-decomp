#include "m2c_prelude.h"
#include "task_callback.h"

/* Warning: missing "jr $ra" in last block of func_0023DF30 (.L0023A398). */

s32 func_0021EA20(s32);
u8 * func_0021EA50();
M2C_UNK func_0023DCD0();
extern u8 *D_00428160;
extern f32 D_00428304;
extern void func_0023D990();
extern void func_0023DE30();

typedef struct Sub30 {
  f32 timer;
  s32 pad4;
  s32 count;
  s32 padC[5];
  u8 *owner;
  s32 flag;
} Sub30;

typedef struct Obj {
  u8 pad0[0x1C];
  void *func;
  u8 pad20[0x10];
  Sub30 sub;
} Obj;

void func_0023DF30(Obj *arg0)
{
    Sub30 *s;
    s32 *info;
    u8 *o;
    if (*((s32 *)(D_00428160 + 0x892C)) == 0) {
        s = &arg0->sub;
        info = (s32 *)func_0021EA50(func_0021EA20(s->pad4));
        if (info[0] & 4) {
            if (s->flag != 0) {
                s->flag = 0;
                s->timer = 0.0f;
                if (info[3] >= 9999)
                    s->count = 9999;
                else
                    s->count = info[3];
            } else if (info[3] != s->count) {
                s->timer = 0.0f;
                if (info[3] >= 9999)
                    s->count = 9999;
                else
                    s->count = info[3];
            } else {
                s->timer += D_00428304;
            }
        } else {
            s->flag = 1;
            s->timer += D_00428304;
        }
        func_0023DCD0(s, 1);
        if (!(info[0] & 4) && !(s->timer < 60.0f)) {
            set_task_callback(arg0, func_0023DE30);
            o = s->owner;
            set_task_callback(o, func_0023D990);
            s->timer = 0.0f;
        }
    }
}

#if 0
void FUN_0023a240_old(u8 *arg0);

#endif
