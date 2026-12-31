#include "m2c_prelude.h"

#include "task_callback.h"

typedef struct Task Task;

typedef struct Item {
  s32 id;
  s32 unknown_04;
  s32 time;
  s32 delay;
  s32 unknown_10;
  s32 length;
  u8 unknown_18[0x18];
} Item;

typedef struct Group {
  s32 id;
  s32 unknown_04;
  s32 time;
  s32 unknown_0C;
  s32 commands[3];
  s32 times[3];
  s32 command;
  s32 unknown_2C;
} Group;

typedef struct Resource {
  u8 unknown_00[0x1C];
  s32 *records;
} Resource;

typedef struct Work {
  u8 unknown_000[0x18];
  Task *task;
  u8 unknown_01C[8];
  Resource *resource;
  u8 unknown_028[0x28];
  s32 level;
  s32 selected;
  u8 unknown_058[4];
  u8 is_direct;
  u8 unknown_05D[0x33];
  Item items[8];
  Group group;
  Item last;
  void *profile;
} Work;

typedef struct State {
  s32 step;
  s32 unknown_04;
  s32 mode;
  s32 count;
} State;

struct Task {
  u8 unknown_00[0x30];
  State state;
};

extern Work *D_0042838C;
extern f32 D_004960D4[];
extern s32 D_0040BD94[];
extern void func_0026F9A0(void);
extern void func_0026FAE0(void);
extern void cleanup_audio_routes(s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[];
extern u8 D_004283E0[8];
extern void func_00119B48(void *);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_001F3620(s32, s32);
extern void func_00273F20(void);
extern void func_00274030(void);
extern void func_00294360(void);
extern void func_002BD7D0(u64, u8);
extern const char D_00422A08[];
extern u8 D_00543C90[][0xD6C0];
extern void func_0026D430(void);
extern void func_0026D5A0(void);
extern void func_00273350(s32);
extern void func_0027B7A0(s32);
extern void func_00276F60(s32);
extern void func_002943F0(s32, s32, s32, s32, s32, s32, s32, s32, s64);
extern void func_002ED840(s32, s32, void *);
extern void func_001F2650(void *, void *);
extern void func_001F2510(void *);
extern void func_001F3580(void);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memcpy(void *, const void *, u32);
extern void func_0026DEA0(), func_0026F670(), func_0026F450(), func_0026F1F0(), func_0026EF90();

static inline void stop_voice(s32 route)
{
  set_audio_route_state(route, 1);
}

static inline s32 step(State *state, s32 selected, s32 change)
{
  return (selected + state->count + change) % state->count;
}

static inline s32 get_choice(void)
{
  return D_0042838C->selected;
}

static inline s32 get_repeated(void)
{
  return D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0]);
}

static inline s32 get_pressed(void)
{
  return D_0058664E[0] | D_00586706[0];
}

static inline void stop_item(s32 index)
{
  Item *item = &D_0042838C->items[index];
  item->unknown_10 = -1;
  item->time = 0;
}

static inline void start(s32 animation, s32 index)
{
  Item *item;
  s32 line;

  D_0042838C->items[6].unknown_10 = animation;
  stop_item(5);
  line = D_0040BD94[index];
  cleanup_audio_routes(1);
  set_audio_route_gain(1, D_004960D4[0]);
  set_audio_route_state(1, 0);
  request_audio_resource_on_route(1, line | 0x20000, 0);
}

static inline void play_sound(s32 sound)
{
  func_00145200(0, 0, D_004960D0[0]);
  if (!(D_004960D0[0] <= 0.0f))
    func_00145040(0, 0, sound, 0);
}

static inline void set_time(Item *item, s32 time)
{
  item->time = time;
}

static inline void restart(s32 index, s32 id)
{
  Item *item = &D_0042838C->items[index];

  item->id = id;
  set_time(item, 0);
}

static inline void stop_line(void)
{
  Item *item;

  D_0042838C->items[6].unknown_10 = -1;
  stop_item(5);
}

static inline void show_last(void)
{
  Item *item = &D_0042838C->last;
  item->id = 1;
  item->time = 0;
  item->unknown_10 = 0;
}

static inline void show_options(void)
{
  Item *item;
  Group *group;

  restart(0, 3);
  restart(1, 0xD);
  item = &D_0042838C->items[2];
  item->id = 0x43;
  item->unknown_10 = 0x44;
  item->time = 0;
  group = &D_0042838C->group;
  group->id = 0x3A;
  group->command = 0x3B;
  group->time = 0;
  item = &D_0042838C->items[3];
  item->id = 0xE;
  item->time = 0;
  item->length = 0;
  D_0042838C->items[4].delay = 1;
  D_0042838C->items[5].unknown_10 = -1;
  restart(6, 0xF);
  stop_line();
  show_last();
}

/* Handles the buttons in the item list of the shop. */
void func_0026E020(Task *task)
{
  State *state = &task->state;
  s32 selected;
  s32 repeated;
  s32 pressed;
  Item *item;

  repeated = get_repeated();
  pressed = get_pressed();
  selected = D_0042838C->selected;
  func_0026D430();
  func_0026D5A0();
  if (pressed & 0x1000) {
    play_sound(5);
    stop_voice(1);
    if (D_0042838C->is_direct == 0) {
      {
        Group *group = &D_0042838C->group;
        group->id = 0x3C;
        group->time = 0;
      }
      restart(2, 0x45);
      show_last();
      stop_line();
      set_task_callback(task, func_0026F670);
      func_002943F0(6, 0, D_0042838C->level, 0, 0, 0, 0, 0, 0x1F);
      return;
    } else {
      void *profile = allocate_pool_block(0xD6C0, 0, D_00422A08, 0xBB6);
      memcpy(profile, D_00543C90[D_0042838C->level], 0xD6C0);
      func_001F2650(profile, D_004283E0);
      func_001F2510(profile);
      func_001F3580();
      func_002ED840(4, D_0042838C->level, profile);
      D_0042838C->profile = profile;
      set_task_callback(task, func_0026DEA0);
    }
    return;
  }
  if (pressed & 0x4000) {
    play_sound(3);
    switch (selected) {
    case 0:
      stop_voice(1);
      func_00273350(D_0042838C->level);
      show_options();
      set_task_callback(task, func_0026F450);
      return;
    case 1:
      stop_voice(1);
      func_0027B7A0(D_0042838C->level);
      show_options();
      set_task_callback(task, func_0026F1F0);
      return;
    case 2:
      stop_voice(1);
      stop_line();
      func_00276F60(D_0042838C->level);
      state->step = 0;
      set_task_callback(task, func_0026EF90);
      return;
    }
  }
  if (pressed & 1) {
    func_002BD7D0(0x0080004000040000, 3);
    return;
  }
  switch (repeated & 0xF0) {
  case 0x10:
    selected = step(state, selected, -1);
    play_sound(2);
    break;
  case 0x40:
    selected = step(state, selected, 1);
    play_sound(2);
    break;
  }
  if (D_0042838C->selected != selected) {
    Group *group = &D_0042838C->group;
    group->commands[D_0042838C->selected] = 0x38;
    group->times[get_choice()] = 0;
    group->commands[selected] = 0x39;
    group->times[selected] = 0;
    switch (selected) {
    case 0:
      start(9, 0);
      break;
    case 1:
      start(10, 1);
      break;
    case 2:
      start(11, 2);
      break;
    }
  }
  D_0042838C->selected = selected;
}
