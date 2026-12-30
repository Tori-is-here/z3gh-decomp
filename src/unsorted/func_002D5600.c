#include "m2c_prelude.h"

typedef struct RenderRecordNode RenderRecordNode;
typedef void (*TaskCallback)(void *);

extern s32 func_0021EC40(u32);
extern s32 func_0021EC70(s32);
extern void func_002D4BC0(void *, void *, s32);
extern void func_002D4EE0(void *, void *, s32, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern s32 find_character_animation_scale_key_index(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void func_002D54C0(void *);
extern s32 D_00427A04;
extern s32 D_00427EB8;
extern void *D_00428160;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern f32 D_00428304;
extern s32 D_004284EC;

extern s32 D_004284EC;
static inline void *checked_callback(void *callback) { if (callback == 0) { return 0; } return callback; }
void func_002D5600(void *task_data)
{
    u8 *task = (u8 *) task_data;
    u8 *context = (u8 *) D_00427A04;
    s32 freeze; s32 node_resource;
    u8 *state;
    u8 *child;
    u8 *character;
    s32 scale;
    s32 flags;
    TaskCallback callback;
    if (D_00428160 != 0)
    {
        freeze = *((s32 *) (((u8 *) D_00428160) + 0x892C));
    }
    else
    {
        freeze = 0;
    }
    if (freeze != 0) { return; } 
        state = task + 0x30;
        child = (*((u8 **) (task + 0x30))) + 0x30;
        character = (u8 *) func_0021EC70(*((s32 *) (task + 0x3C)));
        scale = find_character_animation_scale_key_index(*((s32 *) (state + 0xC)));
        *((f32 *) (state + 8)) += D_00428304;
        if (((*((u32 *) func_0021EC40(*((u32 *) (state + 0xC))))) & 0x80) && (!((*((s32 *) (context + 0x10B0))) & 8))) { if (D_004284EC == 0)
            {
                func_002D4EE0(child, character, scale, 2);
                D_004284EC = 1;
            }
        }
        else
        {
            D_004284EC = 0;
        }
        func_002D4BC0(child, character, 2);
        node_resource = *((s32 *) (context + 0x1110)); D_004282F8 = node_resource;
        D_00428300 = 0x04010000;
        D_004282FC = 0;
        set_resource_translation_context((u8 *) node_resource, 0x04010000);
        D_00427EB8 = 0;
        advance_render_animation_node(*((RenderRecordNode **) (child + 0x14)), 1.0f);
        flags = *((s32 *) (character + 0xCC));
        if (flags & 0x20040000)
        {
            if (((*((f32 *) (state + 8))) < (*((f32 *) (state + 4))))) { return; } if (flags & 0x20000000) { return; } } else if (!((*((f32 *) (character + 0xE4))) <= 0.0f)) { return; } 
            *((f32 *) (state + 8)) = 0.0f;

            func_002D4EE0(child, character, scale, 1);
            *((TaskCallback *) (task + 0x1C)) = checked_callback(func_002D54C0);
     }
