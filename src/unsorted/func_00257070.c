#include "m2c_prelude.h"
u8 *func_00217720(s16, s32);
M2C_UNK memset_00125858();
u8 *register_tcb();
extern void func_00256EF0();
extern void func_00256E90();
extern u8 func_00256F20[];
extern void (*D_00409010[])(u8 *);
extern u8 *D_00427A5C;
extern u8 *D_00427A64;
extern u8 *g_render_data_base;
extern u8 D_00422450[];
typedef struct Header { u32 a[2]; u8 *data; void (*callback)(void); u32 b[2]; float time; } Header;
void func_00257070(u8 *arg0, u8 *arg1, u8 *arg2)
{
  u8 *obj;
  u8 *p;
  u8 *entry;
  u8 *task;
  float *new_var;
  s32 enabled;
  s32 value;
  obj = func_00217720(*((s16 *) (arg0 + 0x1350)), 1);
  if (obj)
  {
    {
      u8 *data = func_00256F20;
      void (*callback)(void) = func_00256EF0;
      ((Header *) obj)->data = data;
      ((Header *) obj)->callback = callback;
    }
    *((s32 *) (obj + 0x18)) = 0xBF800000;
    p = obj + 0x20;
    entry = (D_00427A5C + ((*((s32 *) (arg0 + 0x1350))) * 0x480)) + 0x10;
    if (arg2)
    {
      if (g_render_data_base)
      {
        enabled = *((s16 *) (g_render_data_base + 0x8984));
      }
      else
      {
        enabled = (s16) 0;
        if ((entry && entry) && entry)
        {
        }
      }
      if (enabled)
      {
        u8 *src = arg2;
        u8 *dst = p + 0x20;
        /* VU0 macro code */
asm {
lqc2 vf1, 0(src)
sqc2 vf1, 0(dst)
}
        *((s16 *) (p + 4)) |= 4;
      }
    }
    *((float *) p) = *((float *) (arg1 + 0x24));
    *((s16 *) (p + 6)) = *((s32 *) (arg1 + 0xC8));
    *((u8 **) (p + 8)) = arg0;
    *((u8 **) (p + 0xC)) = arg1;
    *((s32 *) (entry + 0x18)) = 0;
    if (*((s32 *) (arg1 + 0xD8)))
    {
      *((s16 *) (p + 4)) |= 0x1C00;
    }
    else
    {
      *((s16 *) (p + 4)) |= 0x1400;
    }
    value = *((s16 *) (p + 6));
    *((s16 *) (p + 6)) = value + ((s16) ((((*((s16 *) (entry + 0x2A))) * 25) * value) / 100));
    *((u8 **) (D_00427A64 + 0x30)) = register_tcb(func_00256E90, 0, 0x3710, 0x400, 0x800002, D_00422450);
    task = (*((u8 **) (D_00427A64 + 0x30))) + 0x30;
    memset_00125858(task, 0, 8);
    *((u8 **) task) = p;
    D_00409010[*((s16 *) ((*((u8 **) (p + 0xC))) + 0x10))](p);
  }
}
