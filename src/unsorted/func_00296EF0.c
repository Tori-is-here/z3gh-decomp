#include "m2c_prelude.h"

typedef struct { s32 a; s32 b; s32 c; f32 d; f32 e; } Ent;
void func_001347C0(s32);
void func_001347D0(f32, f32);
void func_00134800(f32, f32);
void func_002954B0(void);
void func_00295B40(void);
void func_00295D50(void);
void set_render_control_flag_0x80(s32);
extern Ent D_0040C6E0[];
extern u8 *g_mode_reset_word_00428454;

void func_00296EF0(void)
{
  Ent *e;
  s32 st = *(s32 *)(g_mode_reset_word_00428454 + 0x1AB0);
  switch (st)
  {
    case 0:
      if (*(s16 *)(*(u8 **)(g_mode_reset_word_00428454 + *(s8 *)(g_mode_reset_word_00428454 + 0x1AB5) * 4) + 4) != 3)
        return;
      func_00295D50();
    case 1:
      *(s32 *)(g_mode_reset_word_00428454 + 0x1AB0) = 2;
    case 2:
    default:
      break;
  }
  e = &D_0040C6E0[*(s8 *)(g_mode_reset_word_00428454 + 0x1AB4)];
  set_render_control_flag_0x80(1);
  func_001347C0(e->a);
  func_00134800((f32)e->b, (f32)e->c);
  func_001347D0(e->d, e->e);
  func_00295B40();
  func_002954B0();
}
