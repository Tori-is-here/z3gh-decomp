#include "m2c_prelude.h"
#include "character_light_transform.h"

void *memset_00125858(void *, s32, u32);
u8 *get_current_collision_scene_record_plus_10(void);
void set_character_light_selector(void *, s32);
extern u8 *g_render_data_base;
extern void (*g_lighting_scene_setup_callbacks[])(s32, const void *);

typedef struct {
  CharacterLightTransformOwner *owner;
  TransformRecord50 *record;
} LightEntry;

typedef union {
  u128 aligned[3];
  struct {
    s32 mode;
    u8 padding[12];
    u8 vector[16];
    u8 tail[16];
  } config;
} LightSetup;

static inline void seed_light_setup(s32 option)
{
  LightSetup context;
  s32 selector = option != 0 ? 0 : -1;
  const u8 *src;
  u8 *dst;
  memset_00125858(&context, 0, 0x30);
  context.config.mode = 0;
  src = get_current_collision_scene_record_plus_10();
  dst = context.config.vector;
  /* VU0 macro code */
  asm volatile {
    lqc2 vf1, 0(src)
    sqc2 vf1, 0(dst)
  }
  g_lighting_scene_setup_callbacks[0](selector, &context);
}

void initialize_character_light_scene_owners(void)
{
  u8 *render = g_render_data_base;
  LightEntry *entries = (LightEntry *)(render + 0x268);
  s32 i = 0;
  s32 count = (s32)((u32) *(s32 *)(render + 0x8918) * 2u + 1u);
  for (; i < count; ++i) {
    CharacterLightTransformOwner *owner = allocate_character_light_transform_owner();
    LightEntry *entry = &entries[i];
    entry->owner = owner;
    entry->record = entry->owner->transform_record;
    set_character_light_selector(entry->owner, i);
  }
  seed_light_setup(0);
}
