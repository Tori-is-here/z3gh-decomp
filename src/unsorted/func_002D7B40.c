#include "m2c_prelude.h"

void func_00145710(void *);
extern u8 D_00576750[];
extern u8 D_0057675C[];
extern u8 D_00576764[];

void func_002D7B40(s32 arg0, s32 arg1)
{
  s32 off;
  switch (arg1) {
  case 9:
    off = arg0 * 0x28;
    func_00145710(D_00576750 + off + 0x18);
    *(s32 *)(D_0057675C + off) = 0;
    *(s32 *)(D_00576764 + off) = 0;
    break;
  }
}
