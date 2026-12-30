#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderStateRecord RenderStateRecord;
typedef struct Record Record;
typedef void (*SceneCallback)(void *);
s32 func_00145040(s32, s32, s32, s32 *);
s32 func_00145200(s32, s32, f32);
void func_001F3600(s32, s32);
void func_001F3620(s32, s32);
void func_002696E0(s32, void *);
void advance_render_animation_node(RenderRecordNode *, float);
void collect_render_queue_records(u8 *);
void flush_render_queue_records(void);
s32 get_audio_route_state(s32);
void load_default_render_state_record(Record *);
void pop_render_state_mask(void);
void pop_render_state_record(void);
void push_render_state_mask(s32, s32);
void push_render_state_record(const RenderStateRecord *);
void set_resource_translation_context(u8 *, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern u16 D_0058664E[], D_00586706[];
extern s8 D_0046A5D9[];
extern f32 D_004960D0[];
extern void func_00267610(void *);
extern void func_00267790(void *);

void func_00267880(void *task)
{
  u8 *arg0 = (u8 *)task;
  u8 record[0x50];
  u8 *base;
  u8 *first;
  u8 *second;
  u8 *context;
  float timer;
  float next_timer;
  context = *((u8 **) (arg0 + 0x34));
  base = arg0 + 0x30;
  D_004282F8 = context;
  D_00428300 = 0x1000;
  D_004282FC = 0;
  set_resource_translation_context(context, 0x1000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  load_default_render_state_record((Record *)record);
  *((float *) (record + 8)) = 7000.0f;
  push_render_state_record((const RenderStateRecord *)record);
  push_render_state_mask(0, -1);
  first = *((u8 **) (base + 8));
  second = *((u8 **) (base + 0xC));
  context = *((u8 **) (base + 4));
  D_004282F8 = context;
  D_00428300 = 0x1000;
  D_004282FC = 0;
  set_resource_translation_context(context, 0x1000);
  g_mode_render_context_reset_word_00427EB8 = 0;
  if (first != 0)
  {
    advance_render_animation_node((RenderRecordNode *)first, 1.0f);
    collect_render_queue_records(first);
  }
  if (second != 0)
  {
    advance_render_animation_node((RenderRecordNode *)second, 1.0f);
    collect_render_queue_records(second);
  }
  pop_render_state_record();
  pop_render_state_mask();
  flush_render_queue_records();
  if (((*D_0058664E) | (*D_00586706)) & 0x4008)
  {
    func_00145200(0, 0, *D_004960D0);
    if (!(*D_004960D0 <= 0.0f)) {
      func_00145040(0, 0, 0, 0);
    }
    func_002696E0(0, base);
    *((u16 *)(base + 0x1C)) |= 1U;
    *((SceneCallback *)(arg0 + 0x1C)) = (&func_00267610 == 0) ? 0 : &func_00267610;
    return;
  }
  timer = *((f32 *)(base + 0x14)) - D_0042803C;
  next_timer = timer - 1.0f;
  *((f32 *)(base + 0x14)) = timer;
  *((f32 *)(base + 0x14)) = next_timer;
  if ((next_timer <= 0.0f) || (get_audio_route_state(0) == 5))
  {
    *D_0046A5D9 ^= 1;
    switch (*D_0046A5D9) {
      case 0:
        func_001F3620(2, 0);
        break;
      case 1:
        func_001F3620(3, 0);
        break;
    }
    func_001F3600(10, 0);
    *((SceneCallback *)(arg0 + 0x1C)) = (&func_00267790 == 0) ? 0 : &func_00267790;
  }
}
