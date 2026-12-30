#include "m2c_prelude.h"

typedef struct N { u8 pad[2]; u8 a; u8 b; s32 id; u8 p[0x14]; struct N *next; } N;
extern u32 D_0042826C;
extern N *D_005403BC[];
extern N D_005403C0[];

void average_animation_event_subscription_selectors(u8 *arg0, s32 arg1)
{
  u32 n = D_0042826C;
  N *p = D_005403BC[0];
  u32 sum = 0;
  u32 flag = 0;
  if (n == 0) {
    arg0[2] = 0;
    arg0[3] = 0;
    return;
  }
  while (p != D_005403C0) {
    if (arg1 == -1 || p->id == arg1 || p->id == -1) {
      sum += p->a;
      flag |= p->b;
      p = p->next;
    }
  }
  sum = sum / n;
  if (sum > 0xFF) sum = 0xFF;
  if (flag != 0) flag = 1;
  arg0[2] = sum;
  arg0[3] = flag;
}
