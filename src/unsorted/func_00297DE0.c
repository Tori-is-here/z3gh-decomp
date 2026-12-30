#include "m2c_prelude.h"

void func_002C72E0(void);
void collect_render_node_graph(void *, s32);
void retire_tcb_record(void *);
extern u8 *D_0055EC64[];
extern void *D_0055EC7C[];
extern void *D_0055EC80[];
extern void *D_0055EC84[];
extern void *D_0055ECB4[];
extern void *D_0055ECB8[];
extern void *D_0055ECBC[];
extern u8 *D_0055ECC4[];
extern void advance_hyper_control_overlay_fade_out(void);

void func_00297DE0(void)
{

  if ((*D_0055ECB8) != 0)
  {
    collect_render_node_graph(*D_0055ECB8, 1);
    *D_0055ECB8 = 0;
  }
  if ((*D_0055EC80) != 0)
  {
    retire_tcb_record(*D_0055EC80);
    *D_0055EC80 = 0;
  }
  if ((*D_0055ECB4) != 0)
  {
    collect_render_node_graph(*D_0055ECB4, 1);
    *D_0055ECB4 = 0;
  }
  if ((*D_0055EC7C) != 0)
  {
    retire_tcb_record(*D_0055EC7C);
    *D_0055EC7C = 0;
  }
  if ((*((s8 *) (((s8 *) *D_0055ECC4) + 0x11E6))) == 0)
  {
    if ((*D_0055ECBC) != 0)
    {
      collect_render_node_graph(*D_0055ECBC, 1);
      *D_0055ECBC = 0;
    }
    if ((*D_0055EC84) != 0)
    {
      retire_tcb_record(*D_0055EC84);
      *D_0055EC84 = 0;
    }
  }
  func_002C72E0();
  {
    typedef struct {u8 pad[0x1c];void (*callback)(void);u8 pad20[0x20];u32 duration;} OverlayTask;
    OverlayTask **overlay_slot;
    OverlayTask *overlay;
    ((OverlayTask *)*D_0055EC64)->duration=0x41800000u;
    overlay_slot=(OverlayTask **)D_0055EC64; overlay=*overlay_slot;
    overlay->callback=advance_hyper_control_overlay_fade_out==0?0:advance_hyper_control_overlay_fade_out;
  }
}
