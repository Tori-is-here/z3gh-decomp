#include "m2c_prelude.h"
#include "dialog_tables.h"

s8 func_00282AE0(void *);
s8 func_00282AF0(void *);
s16 func_00282B10(void *);
s16 func_00282B20(void *);
void func_00282B60(void *);
typedef struct { u8 pad[0xB8]; } Entry;
extern Entry D_0058664E[];
extern void func_00314710(u8 *);
extern void func_003147D0(void *);

typedef struct { void *a0; u8 pad[4]; u8 *a8; u8 pad2; u8 d; u8 e; } Sub;
typedef struct { u8 pad[0x1c]; void (*fn)(); u8 pad2[0x10]; Sub s; } Obj;

void func_00314840(Obj *arg0)
{
    Sub *s = &arg0->s;
    if (func_00282AE0(s->a0) == 1) {
        void (*f)();
        *(s->a8 + s->d + 0x11) = 1;
        f = func_003147D0;
        if (f == 0)
            f = 0;
        else
            f = func_003147D0;
        arg0->fn = f;
        return;
    }
    D_00578816[s->d] = func_00282B20(s->a0);
    D_0057881A[s->d] = func_00282B10(s->a0);
    if (func_00282AF0(s->a0) != 5) {
        if ((*((u8 **)(((u8 *)s) + 8)))[0x10] != 2) {
            if (*((u16 *)(&D_0058664E[s->d])) & 0x300) {
                s->e = 1;
                D_00578812[s->d] = 1;
                func_00282B60(s->a0);
                {
                    void (*g)() = func_00314710;
                    if (!g)
                        g = 0;
                    arg0->fn = g;
                }
            }
        }
    }
}
