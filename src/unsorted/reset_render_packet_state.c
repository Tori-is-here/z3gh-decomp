#include "m2c_prelude.h"

M2C_UNK func_00146E20();
extern M2C_UNK D_00412480[];
extern s32 D_00427EA0;
extern s32 D_00427EA4;
extern s32 D_00427EA8;
extern s32 D_00427EAC;
extern s32 D_00427EB0;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern volatile s32 D_00427EC0;
extern volatile s32 D_00427EC4;
extern volatile s32 D_00427EC8;
extern volatile s32 D_00427ECC;
extern volatile s32 D_00427EF0;
extern s32 D_00427F08;
extern s32 D_00427F0C;
extern s32 D_00434540[];
extern M2C_UNK *D_00434544[];
extern s64 D_00434548[];

void reset_render_packet_state(void)
{
  unsigned short new_var;
  D_00427EA8 = D_00427EA0;
  D_00427EAC = D_00427EA4;
  D_00427EB0 = 0;
  D_00427EC0 = -1;
  D_00427EC4 = -1;
  D_00427EF0 = -1;
  D_00427F08 = 0;
  D_00427F0C = 0;
  g_mode_render_context_reset_word_00427EB8 = 0;
  D_00427EC8 = -1;
  D_00427ECC = -1;
  *D_00434540 = 0x3000001E;
  *D_00434544 = D_00412480;
  *D_00434548 = 0;
  func_00146E20(2);
}
