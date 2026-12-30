#include "m2c_prelude.h"

void func_0028DFB0(s32);
extern s32 D_004285F8;
extern s32 D_004285FC;
extern s32 D_004283F0;
extern s32 D_004283F8;
extern void (*D_00428444)();
extern void func_002928C0();
extern void func_00293080();
extern void func_00294200();

typedef struct { u8 pad[0x1C]; void (*f)(); } S;

void func_002931B0(S *arg0)
{
  void (*p)();
  switch (D_004285F8)
  {
    case 2:
      break;

    case 3:
      D_004285FC = -5;
      break;

    default:
      return;

  }

  if (D_004285FC == 0)
  {
    func_0028DFB0(0xD);
    p = func_00294200;
    arg0->f = p == 0 ? 0 : p;
    D_004283F0 = 0x3C;
    p = func_00293080;
    D_00428444 = p;
  }
  else
  {
    func_0028DFB0(0xE);
    p = func_00294200;
    arg0->f = p == 0 ? 0 : p;
    D_004283F8 = 3;
    p = func_002928C0;
    D_00428444 = p;
  }
}
