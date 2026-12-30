#include "m2c_prelude.h"

void func_00246430(void);
void func_002465E0(void);
void initialize_async_read_runtime_config_defaults(void);
void register_tcb(void *fn, s32 a, s32 size, s32 b, s32 c, void *d);
extern u8 *D_00427A58;
extern u8 D_00422320[];
extern u8 D_00422330[];
extern void func_00247180();
extern void func_00247360();

void func_00248480(void)
{
  initialize_async_read_runtime_config_defaults();
  register_tcb(func_00247360, 0, 0x5800, 0x400, 0x20000, D_00422320);
  register_tcb(func_00247180, 0, 0x3700, 0x400, 0x20000, D_00422330);
  if (*(s16 *)(D_00427A58 + 0x3D0) == 0)
  {
    func_002465E0();
  }
  func_00246430();
}
