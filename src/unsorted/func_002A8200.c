#include "m2c_prelude.h"

void func_002895D0(s32);
void func_002895F0(s32, s32);
void func_002896C0(void);
void func_002898F0(void);
s32 func_002A7A50(s32);
void func_002A7F30(s32);
f32 func_002B7BA0(void);
extern u8 *D_00428480;
extern u8 D_0049C020[];
extern s32 D_004C6F08[];
extern void func_002A8120();

void func_002A8200(u8 *arg0)
{
  unsigned int new_var;
  u8 *p = D_00428480;
  s32 a1;
  *((f32 *) (p + 0x5C)) += func_002B7BA0();
  func_002A7F30(0);
  func_002898F0();
  func_002896C0();
  if (func_002A7A50(3) == 0)
  {
    *((f32 *) (p + 0x5C)) = 10.0f;
    *((f32 *) (p + 0x60)) = 10.0f;
    {
      *((void **) (arg0 + 0x1C)) = (func_002A8120 == 0) ? (0) : ((void *) func_002A8120);
    }
    {
      u8 *b = D_0049C020;
      a1 = (new_var = *((s32 *) (p + 0xF4))) + D_004C6F08[0];
      if (a1 > 0xF1B30)
      {
        a1 = 0xF1B30;
      }
      func_002895F0(*((s32 *) (b + 0x2AEE8)), a1);
    }
    func_002895D0(0xA);
  }
}
