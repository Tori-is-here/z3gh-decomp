#include "m2c_prelude.h"

s32 register_tcb(void *fn, s32 a1, s32 a2, s32 a3, s32 a4, void *a5);
extern M2C_UNK func_00267280[];
extern M2C_UNK D_00422900[];
extern M2C_UNK D_00422910[];
extern f32 D_0042803C;
extern s32 D_00428344;
extern s32 D_00428348;
extern s32 D_0042834C;
extern f32 D_00428350;
extern s32 D_00428354;
extern s32 D_0042835C;
extern s32 D_00428358;
extern M2C_UNK func_00266E60[];

void initialize_fade_controller(void)
{
  D_00428348 = 0xA;
  D_0042834C = 0;
  D_00428358 = 0;
  D_0042835C = 0;
  D_00428354 = 0;
  D_00428350 = 0.01f * D_0042803C;
  D_00428344 = register_tcb(func_00267280, 0, 0xFF00, 0, 1, D_00422900);
  register_tcb(func_00266E60, 0, 0xFF10, 0, 1, D_00422910);
}
