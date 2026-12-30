#include "m2c_prelude.h"
#include "task_callback.h"

s8 func_00282AF0(s32);
void func_002831D0(s32);
s32 func_002FAAE0(u8);
void func_00313190(void *);
extern s16 D_0057881E[];
extern s16 D_00578820[];
extern s16 D_00578822[];
extern s16 D_00578824[];
extern s16 D_00578826[];
extern void func_00313870();

typedef struct { u8 pad[8]; s32 a8; s32 pc; s32 a10; u8 pad2[9]; u8 b1d; } S;

void func_00313A90(void *arg0)
{
    S *s = *((S **)(((u8 *)arg0) + 0x30));
    func_00313190(s);
    if (func_00282AF0(s->a8) < 8) {
        return;
    }
    func_002831D0(s->a8);
    s->a8 = 0;
    D_00578822[0] = 0;
    D_0057881E[0] = 0;
    D_00578824[0] = 0;
    D_00578820[0] = 0;
    D_00578826[0] = s->b1d;
    s->a10 = func_002FAAE0(s->b1d);
    *((TaskCallback *)(((u8 *)arg0) + 0x1C)) = checked_callback(func_00313870);
}
