#include "m2c_prelude.h"
s32 func_0021EA20(s32);
s32 func_0021EA50(s32);
typedef struct GalleryGlyph GalleryGlyph;
void func_0023C4B0(GalleryGlyph **,s32,s32,s32,f32);
void build_render_record_from_timeline(const void *,void *,f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void retire_tcb_record(void *);
void set_resource_translation_context(u8 *,s32);
extern u8 *D_00427A04;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern u8 *g_render_data_base;
extern u8 *D_004282F8;
extern s32 D_004282FC,D_00428300;
extern f32 D_00428304;
extern void func_0023CE50(void *);
typedef struct Obj Obj;
extern void func_0023D3B0(Obj *);
typedef struct Task Task;
typedef struct State {
 f32 time;
 s32 flags;
 s32 index;
 GalleryGlyph *data[3];
 u8 *record;
 Task *child;
} State;
struct Task {u8 pad0[0x1C]; void *callback; u8 pad20[0x10]; State state;};
extern void func_0023D0E0(u8 *);
extern void func_0023CD50(void *);
typedef struct {u8 pad0[0x1C]; const void **entries;} Timeline;
typedef struct {u8 pad0[0x1110]; u8 *resource; Timeline *timeline;} Scene;
void func_0023D5D0(Task *task)
{
  u8 *result;
  Scene *base;
  Task *child;
  u8 *resource;
  void *callback;
  if ((*((s32 *) (g_render_data_base + 0x892C))) != 0)
  {
    return;
  }
  {
    State *s = &task->state;
    result = (u8 *) func_0021EA50(func_0021EA20(task->state.flags));
    s->time += D_00428304;
    {
      s32 count;
      if ((*((s32 *) (result + 0xC))) > (1000 - 1))
      {
        count = 999;
      }
      else
      {
        count = *((s32 *) (result + 0x14));
      }
      s->index = count;
    }
    if (!(s->time < 7.0f))
    {
      if (func_0023D3B0 == 0)
      {
        callback = 0;
      }
      else
      {
        callback = (void *) func_0023D3B0;
      }
      task->callback = callback;
      child = s->child;
      if (func_0023CE50 == 0)
      {
        callback = 0;
      }
      else
      {
        callback = (void *) func_0023CE50;
      }
      child->callback = callback;
      s->time = 0.0f;
      base = (Scene *) D_00427A04;
      resource = base->resource;
      D_004282F8 = resource;
      D_00428300 = 0x04010000;
      D_004282FC = 0;
      set_resource_translation_context(resource, 0x04010000);
      g_mode_render_context_reset_word_00427EB8 = 0;
      push_render_state_record(0);
      load_default_render_state_record(0);
      func_0023C4B0(s->data, s->flags, s->index, 1, s->time);
      if (s->flags & 1)
      {
        pop_render_state_record();
      }
      if (s->record)
      {
        *((s32 *) (s->record + 4)) ^= 1;
        push_render_state_record(0);
        {
          Timeline *timeline = base->timeline;
          s32 flags = s->flags;
          u8 *record = s->record;
          const void **entries = timeline->entries;
          u32 index = (((u32) flags) * 3) + 0x3B;
          build_render_record_from_timeline(entries[index], record, s->time);
        }
        pop_render_state_record();
      }
      if (!(s->flags & 1))
      {
        pop_render_state_record();
      }
      return;
    }
    if (!((*((s32 *) result)) & 1))
    {
      if (func_0023D0E0 == 0)
      {
        callback = 0;
      }
      else
      {
        callback = (void *) func_0023D0E0;
      }
      task->callback = callback;
      child = s->child;
      if (func_0023CD50 == 0)
      {
        callback = 0;
      }
      else
      {
        callback = (void *) func_0023CD50;
      }
      child->callback = callback;
      s->time = 0.0f;
      base = (Scene *) D_00427A04;
      resource = base->resource;
      D_004282F8 = resource;
      D_00428300 = 0x04010000;
      D_004282FC = 0;
      set_resource_translation_context(resource, 0x04010000);
      g_mode_render_context_reset_word_00427EB8 = 0;
      push_render_state_record(0);
      load_default_render_state_record(0);
      func_0023C4B0(s->data, s->flags, s->index, 2, s->time);
      if (s->flags & 1)
      {
        pop_render_state_record();
      }
      if (s->record)
      {
        *((s32 *) (s->record + 4)) ^= 1;
        push_render_state_record(0);
        {
          Timeline *timeline = base->timeline;
          s32 flags = s->flags;
          u8 *record = s->record;
          const void **entries = timeline->entries;
          u32 index = (((u32) flags) * 3) + 0x3C;
          build_render_record_from_timeline(entries[index], record, s->time);
        }
        pop_render_state_record();
      }
      if (!(s->flags & 1))
      {
        pop_render_state_record();
      }
    }
    base = (Scene *) D_00427A04;
    resource = base->resource;
    D_004282F8 = resource;
    D_00428300 = 0x04010000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x04010000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    push_render_state_record(0);
    load_default_render_state_record(0);
    func_0023C4B0(s->data, s->flags, s->index, 0, s->time);
    if (s->flags & 1)
    {
      pop_render_state_record();
    }
    if (s->record)
    {
      *((s32 *) (s->record + 4)) ^= 1;
      push_render_state_record(0);
      {
        Timeline *timeline = base->timeline;
        s32 flags = s->flags;
        u8 *record = s->record;
        const void **entries = timeline->entries;
        u32 index = (((u32) flags) * 3) + 0x3A;
        build_render_record_from_timeline(entries[index], record, s->time);
      }
      pop_render_state_record();
    }
    if (!(s->flags & 1))
    {
      pop_render_state_record();
    }
  }
}
