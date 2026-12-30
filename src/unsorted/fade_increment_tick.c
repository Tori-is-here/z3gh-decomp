#include "m2c_prelude.h"

M2C_UNK func_00265430();
M2C_UNK cleanup_audio_routes();
void send_scaled_value_sif_rpc_operation_0x1d(s32, f32);
extern void (*D_0040B9A0[])(f32);
extern s32 D_004285B4;
extern s32 D_00428348;
extern f32 D_0042834C;
extern f32 D_00428350;
extern s32 D_00428354;
extern void (*D_00428358)(void);
extern M2C_UNK (*D_0042835C)(f32);
extern void func_00266F50();

typedef struct
{
  u8 pad[0x1C];
  void (*fn)();
} FadeTask;

void fade_increment_tick(FadeTask *arg0)
{
  s32 mode;
  s32 count;
  M2C_UNK (*progress)(f32);
  void (*cb)(void);
  f32 temp_f1;
  f32 temp_f2;
  temp_f2 = D_0042834C;
  temp_f1 = temp_f2 + D_00428350;
  D_0042834C = temp_f1;
  if (!(temp_f1 < 1.0f))
  {
    if ((temp_f2 < 1.0f) && (D_00428348 != 0))
    {
      cleanup_audio_routes(-1);
    }
    D_0042834C = 1.0f;
    arg0->fn = (&func_00266F50 == (void *)0) ? (void (*)())0 : &func_00266F50;
    cb = D_00428358;
    if (cb)
    {
      cb();
    }
    D_00428358 = (void *) 0;
  }
  if ((mode = D_00428348) == 0)
  {
    if ((progress = D_0042835C) != ((void *) 0))
    {
      progress(D_0042834C);
    }
  }
  else
  {
    D_0040B9A0[mode](D_0042834C);
  }
  if (D_0042834C == 1.0f)
  {
    if (D_004285B4 != 0)
    {
      D_00428354 += 1;
      if ((count = D_00428354) >= 0x14)
      {
        func_00265430(count - 0x14);
      }
    }
    else
    {
      D_00428354 = 0;
    }
  }
  else
  {
    D_00428354 = 0;
  }
  if (D_00428348 != 0)
  {
    send_scaled_value_sif_rpc_operation_0x1d(0, 1.0f - D_0042834C);
  }
}
