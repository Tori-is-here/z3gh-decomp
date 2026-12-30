#include "m2c_prelude.h"

typedef struct { s32 n; s32 entries[7]; } Buf;
M2C_UNK func_00298030();
s32 func_002BC250();
M2C_UNK func_002BC280();
M2C_UNK func_002BC840();
extern s16 * volatile D_0055ECC4[];
extern void run_scene_hyper_control_controller();

void finish_hyper_control_selection_load(u8 *arg0)
{
  Buf buf;
  s32 i;
  M2C_UNK *callback;
  func_00298030();
  switch (func_002BC250(0)) {
  case 9: {
    func_002BC280(0, &buf);
    func_002BC840();
    i = 0;
    if (i < buf.n) {
      s32 *p = &buf.n;
      s32 offset = 0;
      do {
        i++;
        *(s16 *)((u8 *)*D_0055ECC4 + offset + 0x11F0) = p[1];
        p++;
        offset += 2;
      } while (i < buf.n);
    }
    if (i < 7) {
      s32 offset = i * 2;
      do {
        i++;
        *(s16 *)((u8 *)*D_0055ECC4 + offset + 0x11F0) = -1;
        offset += 2;
      } while (i < 7);
    }
    if (&run_scene_hyper_control_controller == (void *)0)
      callback = (M2C_UNK *)0;
    else
      callback = &run_scene_hyper_control_controller;
    *(M2C_UNK **)(arg0 + 0x1C) = callback;
    break;
  }
  default:
    return;
  }
}
