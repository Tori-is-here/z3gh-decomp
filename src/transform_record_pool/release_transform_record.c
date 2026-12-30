#include "m2c_prelude.h"

typedef struct Rec { u8 pad[0x48]; struct Rec *volatile prev; struct Rec *volatile next; } Rec;

extern s32 D_00427F28;
extern Rec *D_00427F2C;
extern Rec *D_00427F30;
extern Rec *D_00435160[];

void release_transform_record(Rec *arg0)
{
  D_00427F28 -= 1;
  if (arg0->next != 0)
    arg0->next->prev = arg0->prev;
  else
    D_00427F30 = arg0->prev;
  if (arg0->prev != 0)
    arg0->prev->next = arg0->next;
  else
    D_00427F2C = arg0->next;
  D_00435160[D_00427F28] = arg0;
}
