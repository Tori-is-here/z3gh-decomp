#include "dialog_tcb.h"
#include "dialog_tables.h"
#include "task_callback.h"

s16 func_002FA920(void *);
void func_002FA950(void);
void func_00313190(void *);
extern s8 D_0046A5D6[];
extern void func_00313D70(void *);

typedef struct { s32 pad0[2]; u8 *h8; s32 pad[1]; void *h10; s32 pad2[11]; s32 h40; } S0;

static inline u8 mkf(u8 a, u8 b) { return a | b; }

void func_003137A0(void *arg0)
{
    S0 *s;
    u8 z;
    s = *((S0 **)(((s8 *)arg0) + 0x30));
    func_00313190(s);
    if (func_002FA920(s->h10) < 6) {
        return;
    }
    func_002FA950();
    z = 0;
    s->h10 = 0;
    z |= (D_0046A5D6[0]) ? (4) : (2);
    s->h8 = func_00283360(5, z, 1, -1, DIALOG_SELECTION_BYTE(D_00578816, 0), 0, 0, 3);
    s->h40 = 0x42200000;
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_00313D70);
}
