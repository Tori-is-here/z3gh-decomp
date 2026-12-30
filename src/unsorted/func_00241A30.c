#include "m2c_prelude.h"

s32 func_0021EA20(s32);
u8 *func_0021EA70(s32);
u8 *func_0021EC70(s32);
void set_render_record_value(s32, s32, float);
void set_resource_translation_context(s32, s32);
void update_render_animation_node(s32);
extern u8 *D_00427A04;
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 D_00541CE0[];

typedef struct {
    s8 pad_0[0x1110];
    s32 unk_1110;
} S_context;

void func_00241A30(s32 arg0)
{
    S_context *context;
    s32 obj;
    u8 *first;
    u8 *second;
    s32 value;
    u8 *entry;
    s32 resource;
    context = (S_context *)D_00427A04;
    obj = func_0021EA20(arg0);
    first = func_0021EC70(obj);
    second = func_0021EA70(obj);
    value = *((s16 *)(first + 0x42));
    entry = D_00541CE0 + arg0 * 0x64 + 0x210;
    if (*((s16 *)(second + 0x42)) != value) {
        if (value > 999)
            value = 999;
        resource = context->unk_1110;
        D_004282F8 = resource;
        D_00428300 = 0x04010000;
        D_004282FC = 0;
        set_resource_translation_context(resource, 0x04010000);
        D_00427EB8 = 0;
        if (*((s32 *)(entry + 0xC))) {
            set_render_record_value(*((s32 *)(entry + 0xC)), 1, value);
            update_render_animation_node(*((s32 *)(entry + 0xC)));
        }
    }
}
