#include "m2c_prelude.h"

void func_0022AA80(s32, void *);
extern s8 *g_render_data_base;

typedef struct { s32 a; s32 b; s32 c; } Arg;

void func_001AF090(void)
{
  Arg arg;
  s8 *p = g_render_data_base;
  s8 *t;
  *(s32 *)(p + 0x8938) = 7;
  *(s32 *)(p + 0x894C) = 0;
  *(s32 *)(p + 0x8950) = 0;
  switch (*(s16 *)(p + 0x7E2)) {
  case 0:
    t = *(s8 **)(p + 0x8978);
    arg.a = *(s32 *)(t + 0x1350);
    arg.b = *(s16 *)(t + 0x13A4);
    arg.c = 1;
    func_0022AA80(0, &arg);
    break;
  case 1:
  case 5:
    arg.a = -1;
    arg.b = -1;
    arg.c = 1;
    func_0022AA80(0, &arg);
    break;
  }
}
