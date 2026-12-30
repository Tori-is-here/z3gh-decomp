#include "wheel_position.h"

typedef WheelPosition Ent;

typedef struct Obj {
  s8 pad0[9];
  s8 arg;
  s8 flag;
  s8 padB;
  s8 count;
  s8 padD[0x13];
  f32 timer;
  s8 pad24[0x14];
  Ent ents[1];
} Obj;

void func_003039A0(Obj *o);
void func_00304170();
extern f32 D_0042803C;

void func_00304020(u8 *arg0)
{
    Obj *o = *((Obj **)(arg0 + 0x30));
    s32 i;
    Ent *e;
    u8 *p;
    void (*cb)();
    i = 0;
    if (i < o->count) {
        p = (u8 *)o;
        do {
            e = (Ent *)(p + 0x2C);
            if (*((s16 *)(p + 0x2C)) != 0 && e->enabled != 0) {
                e->val += e->step;
                func_003037C0(e, o->arg);
            }
            i++;
            p += 0x1C;
        } while (i < o->count);
    }
    func_003039A0(o);
    if ((o->timer -= D_0042803C) > 0.0f) {
        return;
    }
    i = 0;
    if (i < o->count) {
        p = (u8 *)o;
        do {
            e = (Ent *)(p + 0x2C);
            if (*((s16 *)(p + 0x2C)) != 0) {
                e->val = *((s32 *)(((u8 *)o) + e->idx * 8 + 0x474));
                e->step = 0;
                func_003037C0(e, o->arg);
            }
            i++;
            p += 0x1C;
        } while (i < o->count);
    }
    o->flag = 1;
    *((void **)(arg0 + 0x1C)) = ((cb = func_00304170) == 0) ? (0) : (cb);
}
