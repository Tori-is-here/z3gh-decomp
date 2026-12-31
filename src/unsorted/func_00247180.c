#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Resource {
    u8 unknown_000[0x194];
    void *header;
    void *descriptor;
    s32 translation;
    u8 unknown_1A0[4];
} Resource;
typedef struct Row {
    u8 unknown_00[0x20];
    f32 *position;
    u8 unknown_24[8];
    u32 flags;
    u8 unknown_30[9];
    s8 is_shown;
    u8 unknown_3A[6];
    u8 *records[3];
    u8 unknown_4C[0x34];
} Row;
typedef struct Table {
    Row rows[2];
    u8 unknown_100[2];
    s16 count;
} Table;
typedef struct Render {
    u8 unknown_0000[0x60];
    f32 transform[4][4];
    u8 unknown_00A0[0x1C4];
    f32 *view_position;
    u8 unknown_0268[0x874D];
    s8 unknown_89B5;
} Render;
typedef struct Scene {
    u8 unknown_00[0x88];
    s32 has_effect;
} Scene;
extern Render *g_render_data_base;
extern Table *D_00427A54;
extern Resource *D_00427A58;
extern Scene *D_004279D0;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void push_vu_register_state(s32);
extern void copy_vu_matrix_stack_top_or_load(s32);
extern s32 discard_vu_matrix_states(s32);
extern s32 func_00244FE0(s32);
extern void set_resource_translation_context(void *, s32);
extern void set_descriptor_context_pointer(void *);
extern void func_0020C410(f32 *);
extern void func_0020C300(void);
extern void dispatch_descriptor_record_phase_callbacks(u8 *);
extern void func_002178D0(s32);

static inline void use_resource(Resource *resource)
{
    set_resource_translation_context(resource->header, resource->translation);
    if (resource->descriptor != 0)
        set_descriptor_context_pointer(resource->descriptor);
}

void func_00247180(void)
{
    f32 view[4];
    s32 i;

    if (g_render_data_base->unknown_89B5 == 1)
        return;
    push_vu_register_state(0);
    for (i = 0; i < D_00427A54->count; i++) {
        Row *row = &D_00427A54->rows[i];
        Resource *resource = &D_00427A58[i];
        u8 *record;

        if (func_00244FE0(i) != 0 && row->is_shown != 0 && !(row->flags & 1)) {
            g_mode_render_context_reset_word_00427EB8 = 0;
            if (row->flags & 0x80) {
                s32 other;
                if (i == 0)
                    other = 1;
                else
                    other = 0;
                resource = &D_00427A58[other];
            }
            use_resource(resource);
            vu_load_transform(g_render_data_base->transform);
            vu_subtract(view, g_render_data_base->view_position, row->position);
            func_0020C410(view);
            copy_vu_matrix_stack_top_or_load(0);
            vu_translate(row->position);
            record = row->records[0];
            if (record != 0)
                dispatch_descriptor_record_phase_callbacks(record);
            record = row->records[1];
            if (record != 0)
                dispatch_descriptor_record_phase_callbacks(record);
            record = row->records[2];
            if (record != 0)
                dispatch_descriptor_record_phase_callbacks(record);
            copy_vu_matrix_stack_top_or_load(0);
            func_0020C300();
        }
    }
    discard_vu_matrix_states(1);
    if (D_004279D0->has_effect != 0)
        func_002178D0(4);
}
