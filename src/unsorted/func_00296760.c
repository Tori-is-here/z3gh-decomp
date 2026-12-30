#include "m2c_prelude.h"

typedef struct { s32 a, b, c; u8 pad[0x44]; } Ent;
extern u8 *g_mode_reset_word_00428454;

static inline Ent *find(s32 id)
{
  s32 i;
  Ent *e = (Ent *)(g_mode_reset_word_00428454 + 0x430);
  for (i = 0; i < 0x48; i++, e++) {
    if (e->c == id) return e;
  }
  return 0;
}

void func_00296760(s32 arg0, s32 arg1)
{
  Ent *e;
  if (g_mode_reset_word_00428454 == 0) return;
  if (arg0 == -1 || arg1 == -1) return;
  e = find(arg0);
  if (e != 0) e->c = arg1;
}
