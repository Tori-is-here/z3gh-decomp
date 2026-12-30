#include "m2c_prelude.h"

typedef struct Resource { u8 pad[0xA4]; void *context; } Resource;
typedef struct Entry { s32 unk; Resource *resource; u8 pad[0x1C]; } Entry;
typedef struct Descriptor { s32 unk; void *transform; } Descriptor;
typedef struct Object { u8 pad[0x10]; Descriptor *descriptor; } Object;

void func_0012FD00(void);
void func_001F88B0(Descriptor *);
void exchange_render_packed_color_word(s32);
void process_transform_matrix_descriptor(void *);
void set_render_alpha_factor(f32);
void set_resource_translation_context(void *, s32);
void update_render_state_words(s32, s32, s32, s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void *g_render_data_base;
extern Entry *D_004D27D4[];
extern s32 D_004D27E0[];

void func_002F7040(Object *arg0)
{
    void *resource;
    resource = (*D_004D27D4)[*D_004D27E0].resource->context;
    if (resource != 0) {
        g_mode_render_context_reset_word_00427EB8 = 1;
        set_resource_translation_context(resource, 0x02002000);
    }
    func_001F88B0(arg0->descriptor);
    if (!(*(f32 *)((u8 *)g_render_data_base + 0x896C) <= 0.0f)) {
        exchange_render_packed_color_word(*(s32 *)((u8 *)g_render_data_base + 0x8968));
        set_render_alpha_factor(*(f32 *)((u8 *)g_render_data_base + 0x896C));
        update_render_state_words(0x8000, 0, 0, 0x8000, 0);
    }
    process_transform_matrix_descriptor(arg0->descriptor->transform);
    if (!(*(f32 *)((u8 *)g_render_data_base + 0x896C) <= 0.0f)) {
        update_render_state_words(0, 0x8000, 0, 0, 0);
    }
    func_0012FD00();
}
