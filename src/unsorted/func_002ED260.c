#include "m2c_prelude.h"

void func_001F3590(void);
void func_00294360(void);
void release_pool_block(s32);
extern s32 D_004283D0;
extern void func_002ED320();

typedef struct {
  u8 pad[0x18];
  s32 x18;
  u8 pad2[0x24 - 0x1C];
  s32 x24;
  s32 x28;
  s32 x2C;
} Sub;

typedef struct { u8 p[0x1C]; void (*x1C)(); u8 q[0x30-0x20]; Sub s; } Obj;
void func_002ED260(Obj *arg0)
{
    Sub *s;
    s = &arg0->s;
    if (D_004283D0 != 0) {
        switch (D_004283D0) {
        case 1:
            s->x18 = 4;
            break;

        case 2:
            s->x18 = 5;
            break;

        default:
            s->x18 = 3;
            break;
        }

        if (s->x28 != 0 && *((u16 *)(&s->x24)) != 0) {
            release_pool_block(s->x28);
            s->x28 = 0;
            *((u16 *)(&s->x24)) = 0;
        }
        func_001F3590();
        func_00294360();
        s->x2C = 0;
        arg0->x1C = (func_002ED320 == 0) ? (0) : (func_002ED320);
    }
}
