#include "dialog_tcb.h"

void func_00271650(s32);
void func_002828A0(s32);
s32 func_002830C0(void);
s32 func_002BC250(s32);
s32 func_0031C630(void);
void dispatch_registered_resource_format(s32);
void release_file_request(void *, s32);
extern u8 *D_00428394;
extern void func_00272F50();

typedef struct { u8 pad[0x40]; s32 x40; u8 pad2[0xC]; s32 x50; } Obj;
typedef struct { Obj *o[2]; Obj *p[2]; u8 pad[4]; u8 *x14; s32 x18; s32 x1c; } G;

void func_002730E0(u8 *arg0)
{
  s32 i;
  s32 off;
  void *f;
  if ((*((s16 *) ((*((u8 **) (D_00428394 + 4))) + 4))) != 3)
  {
    return;
  }
  if (func_002830C0() == 0)
  {
    return;
  }
  if (func_002BC250(0) != 1)
  {
    return;
  }
  if (func_0031C630() != 1)
  {
    return;
  }
  func_002828A0(0);
  ((G *) D_00428394)->x14 = func_00283360(6, 6, 1, -1, 0, 0, 0, 3);
  for (i = 0, off = 0; i < 2; i++, off += 4)
  {
    G *g = (G *) (D_00428394 + off);
    g->p[0] = (Obj *) g->o[0]->x40;
    ((G *) (D_00428394 + off))->o[0]->x40 = 0;
    release_file_request(((G *) (D_00428394 + off))->o[0], 0);
    ((G *) (D_00428394 + off))->o[0] = 0;
    dispatch_registered_resource_format(((G *) (D_00428394 + off))->p[0]->x50);
    func_00271650((s32) ((G *) (D_00428394 + off))->p[0]);
  }

  f = (void *) func_00272F50;
  ((G *) D_00428394)->x18 = ((G *) D_00428394)->p[0]->x50;
  ((G *) D_00428394)->x1c = ((G *) D_00428394)->p[1]->x50;
  *((void **) (arg0 + 0x1C)) = (func_00272F50 == 0) ? 0 : func_00272F50;
}
