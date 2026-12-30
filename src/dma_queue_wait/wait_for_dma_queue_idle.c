#include "m2c_prelude.h"

typedef struct { s32 a; s16 busy; s16 pad; s32 c; } DmaQ;
extern volatile s32 D_00428130[2];
extern volatile DmaQ D_00436080[];

void wait_for_dma_queue_idle(s32 arg0)
{
  volatile DmaQ *q = &D_00436080[arg0];
  volatile s32 *s = &D_00428130[arg0];
  do {
    while (q->busy != 0) { }
  } while (*s >= 0);
}
