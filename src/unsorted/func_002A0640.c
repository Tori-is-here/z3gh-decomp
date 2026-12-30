#include "m2c_prelude.h"

typedef struct { u8 pad[0x40]; s32 x40; s32 pad44[3]; s32 x50; s32 x54; s32 pad58; s32 x5C; } Res;
typedef struct { u8 pad[0xC]; s32 xC; u8 pad10[0xC]; Res *x1C; } Src;
typedef struct { u8 pad[0x14]; Src *x14; u8 pad18[4]; Res *x1C; } Grp;
typedef struct { u8 pad[4]; s16 x4; } Chk;
typedef struct {
  Res *a[4];
  Res *b[4];
  u8 pad20[0x38];
  s32 x58;
  Grp *x5C;
  s32 x60;
  s32 x64;
  u8 pad68[0x24];
  s32 x8C;
  s32 x90;
  u8 pad94[8];
  s32 x9C[64];
  u8 pad19C;
  s8 state;
  s8 mode;
} G;

void func_0029F9A0(void);
void func_002A0070(void);
void func_002A0480(s32);
s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
void collect_render_node_graph(s32, s32);
void dispatch_registered_resource_format(s32);
void release_file_request(Res *, s32);
extern G *g_mode_reset_word_00428464;

void func_002A0640(s32 arg0)
{
  s32 i;
  s32 j;
  Chk *c;
  switch (g_mode_reset_word_00428464->state) {
  case 0:
    c = *(Chk **)((u8 *)g_mode_reset_word_00428464 + 0xC);
    if (c != 0 && c->x4 != 3) return;
    for (i = 0; i <= 3; i++) {
      Res *r = g_mode_reset_word_00428464->a[i];
      if (r != 0) {
        g_mode_reset_word_00428464->b[i] = (Res *)r->x40;
        g_mode_reset_word_00428464->a[i]->x40 = 0;
        release_file_request(g_mode_reset_word_00428464->a[i], 0);
        g_mode_reset_word_00428464->a[i] = 0;
        dispatch_registered_resource_format(g_mode_reset_word_00428464->b[i]->x50);
      }
    }
    g_mode_reset_word_00428464->x58 = g_mode_reset_word_00428464->b[0]->x50;
    g_mode_reset_word_00428464->x60 = g_mode_reset_word_00428464->b[1]->x50;
    g_mode_reset_word_00428464->x5C = (Grp *)g_mode_reset_word_00428464->b[2]->x50;
    g_mode_reset_word_00428464->x64 = g_mode_reset_word_00428464->b[3]->x50;
    switch (g_mode_reset_word_00428464->mode) {
    case 0:
      func_002A0480(arg0);
      g_mode_reset_word_00428464->state = 2;
      break;
    case 1:
      if (g_mode_reset_word_00428464->x90 != 0) collect_render_node_graph(g_mode_reset_word_00428464->x90, 1);
      g_mode_reset_word_00428464->x90 = acquire_render_record_node(g_mode_reset_word_00428464->x5C->x1C->x54, 0.0f);
      if (g_mode_reset_word_00428464->x8C != 0) collect_render_node_graph(g_mode_reset_word_00428464->x8C, 1);
      g_mode_reset_word_00428464->x8C = build_render_node_from_source(g_mode_reset_word_00428464->x5C->x14->xC, 0.0f);
      for (j = 0; j < 64; j++) {
        if (g_mode_reset_word_00428464->x9C[j] != 0) collect_render_node_graph(g_mode_reset_word_00428464->x9C[j], 1);
        g_mode_reset_word_00428464->x9C[j] = acquire_render_record_node(g_mode_reset_word_00428464->x5C->x1C->x5C, 0.0f);
      }
      g_mode_reset_word_00428464->state = 2;
      break;
    }
    break;
  case 1:
    return;
  case 2:
    break;
  }
  switch (g_mode_reset_word_00428464->mode) {
  case 0:
    func_002A0070();
    break;
  case 1:
    func_0029F9A0();
    break;
  }
}
