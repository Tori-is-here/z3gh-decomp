#include "m2c_prelude.h"

typedef struct { u8 pad[0x44]; s32 x44; u8 p2[8]; s32 x50; } Obj;
typedef struct {
  u8 p0[4]; s32 id; u8 p1[0x28]; Obj *o30; u8 p2[4]; Obj *o38; Obj *o3c; u8 p3[0xC];
  Obj *o4c; Obj *o50; Obj *o54; u8 p4[0xC]; Obj *o64; Obj *o68; Obj *o6c; u8 p5[0xC];
  Obj *o7c; Obj *o80; Obj *o84; Obj *o88; u8 p6[0x34]; Obj *oc0; Obj *oc4; Obj *oc8;
  u8 p7[0x18]; s32 x0e4; s32 x0e8; s32 x0ec;
} G;

void func_00263D90(s32, s32, s32, s32);
void func_00263DF0(s32, s32, s32);
void func_002B0830(s32);
void func_002B0D10(s32, s32, Obj *, s32, s32);
void func_002B0DA0(s32, s32, Obj *, s32, s32);
void func_002B0E30(s32, s32, Obj *, s32, s32);
void func_002B16A0(s32, s32, Obj *, s32);
void func_002B1760(s32, s32, Obj *, s32);
void func_002B1810(s32, s32, s32, Obj *, s32);
void func_002B18F0(s32, s32, Obj *, s32);
void begin_fade_decrement(s32, s32);
s32 initialize_resource_descriptor(s32, s32);
void launch_script_thread_from_callback_slot(s32, s32);
void thunk_FUN_002B18E0(s32, s32, s32, Obj *, s32);
void thunk_FUN_002B1980(s32, s32, Obj *, s32);
extern G *g_mode_reset_word_0042855C;
extern s32 g_mode_reset_word_00428560;

void func_003115F0(void)
{
    G *g = g_mode_reset_word_0042855C;
    func_002B0830(g->id);
    thunk_FUN_002B1980(g->id, 0, g->o64, g->o64->x50);
    func_002B18F0(g->id, 0, g->o68, g->o68->x50);
    thunk_FUN_002B18E0(g->id, 0, 0, g->o6c, g->o6c->x50);
    thunk_FUN_002B1980(g->id, 1, g->o4c, g->o4c->x50);
    func_002B18F0(g->id, 1, g->o50, g->o50->x50);
    thunk_FUN_002B18E0(g->id, 1, 0, g->o54, g->o54->x50);
    func_002B1760(g->id, 0, g->o30, g->o30->x50);
    func_002B16A0(g->id, 0, g->o38, g->o38->x50);
    func_002B16A0(g->id, 1, g->o3c, g->o3c->x50);
    thunk_FUN_002B1980(g->id, 2, g->o7c, g->o7c->x50);
    func_002B18F0(g->id, 2, g->o80, g->o80->x50);
    thunk_FUN_002B18E0(g->id, 2, 0, g->o84, g->o84->x50);
    func_002B1810(g->id, 2, 0, g->o88, g->o88->x50);
    func_002B0E30(g->id, 0, g->oc8, g->oc8->x50, g->oc8->x44);
    func_002B0DA0(g->id, 0xF, g->oc4, g->oc4->x50, g->oc4->x44);
    func_002B0D10(g->id, 0xF, g->oc0, g->oc0->x50, g->oc0->x44);
    g_mode_reset_word_00428560 = initialize_resource_descriptor(g->x0e4, 0);
    func_00263D90(g->x0e8, g_mode_reset_word_00428560, 0x100, 0);
    func_00263DF0(g->x0ec, 0, 0);
    launch_script_thread_from_callback_slot(g->id, 0);
}
