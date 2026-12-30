#include "m2c_prelude.h"

typedef struct SofdecSlot {
    u8 ** volatile object;
    u8 pad[0x10C];
} SofdecSlot;
extern SofdecSlot sofdec_playback_slots[];

s32 is_sofdec_playback_inactive_or_complete(s32 arg0)
{
  s32 i;
  SofdecSlot *slot;
  s32 r;
  if (arg0 != (-1))
  {
    slot = &sofdec_playback_slots[arg0];
    if (slot->object == 0)
    {
      return 1;
    }
    r = (*((M2C_UNK (**)(u8 **)) (((s8 *) (*slot->object)) + 0x20)))(slot->object);
    if ((r != 0) && (r != 3))
    {
      return 0;
    }
  }
  else
  {
    i = 0;
    slot = sofdec_playback_slots;
    while (i <= 0)
    {
      if (slot->object != 0)
      {
        r = (*((M2C_UNK (**)(u8 **)) (((s8 *) (*slot->object)) + 0x20)))(slot->object);
        if ((r != 0) && (r != 3))
        {
          return 0;
        }
      }
      i++;
      slot++;
    }

  }
  return 1;
}
