#include "m2c_prelude.h"
#include "task_callback.h"
typedef void (*Callback)(void *);
typedef struct Node { char pad[0x1c]; Callback cb; } Node;
typedef struct State { Node *owner; s32 state; f32 time; char pad[14]; s16 a,b,c; s16 keys[2]; s16 modes[7]; s16 index; s16 flag; } State;
typedef struct Object { char pad[0x1c]; Callback cb; char pad2[0x10]; State state; } Object;
typedef struct Render { s32 unused; void *node; char pad[0x28]; void *anim; } Render;
typedef struct Root { char pad[0x30]; Render render; } Root;
typedef struct Source { char pad[0x14]; void **table; } Source;
typedef struct Resource { char pad[0x10ec]; const void *context; s32 unused; Source *source; } Resource;
void func_00258E20(State *);
void *func_0025E760(void *,s32);
void advance_render_animation_node(void *,f32);
void *build_render_node_from_source(const void *,f32);
void collect_render_node_graph(void *,s32);
s32 find_character_animation_scale_key_index(s32);
void set_render_record_value(void *,s32,f32);
void set_resource_translation_context(const void *,u32);
void update_render_animation_node(void *);
extern Resource *D_00427A04;
extern s32 D_00427EB8;
extern u8 *D_00428160;
extern const void *D_004282F8;
extern u32 D_004282FC,D_00428300;
extern f32 D_00428304;
extern void func_00259040(void *),func_002590A0(void *),func_002596E0(void *),func_002597D0(void *);
static inline void callback(Node *n, Callback f) { if (!f) f = 0; n->cb = f; }
void func_0025A020(Object *obj)
{
    Resource *res;
    State *s;
    Render *r;
    s32 gate;
    s32 key;
    s32 i;
    s32 id;
    const void *context;
    s16 mode;
    u8 *p;
    u8 *q;
    f32 value;
    s = &obj->state;
    res = D_00427A04;
    r = &((Root *)s->owner)->render;
    if (D_00428160) {
        gate = *((s32 *)(D_00428160 + 0x892c));
    } else {
        gate = 0;
    }
    if (gate == 0) {
        s->time += D_00428304;
        context = res->context;
        D_004282F8 = context;
        D_00428300 = 0x04000000;
        D_004282FC = 0;
        set_resource_translation_context(context, 0x04000000);
        D_00427EB8 = 0;
        advance_render_animation_node(r->anim, 1.0f);
        set_render_record_value(r->node, 1, s->time);
        func_00258E20(s);
        i = 0;
        p = (u8 *)s;
        q = (u8 *)s;
        do {
            key = find_character_animation_scale_key_index(*((s16 *)(p + 0x20)));
            mode = *((s16 *)(q + s->index * 2 + 0x24));
            switch (mode) {
            case 1:
                value = 1.0f;
                break;

            case 2:
                value = 2.0f;
                break;

            case 4:
                value = 4.0f;
                break;

            case 8:
                value = 3.0f;
                break;

            default:
                value = 0.0f;
                break;
            }

            if (i == 0) {
                id = (key & 1) * 3 + 0x7d;
            } else {
                id = (key & 1) * 3 + 0x83;
            }
            set_render_record_value(func_0025E760(r->node, id), 0, value);
            i++;
            p += 2;
            q += 6;
        } while (i < 2);
        update_render_animation_node(r->node);
        if (!(s->time < 90.0f)) {
            if (s->flag == 1) {
                s->state = 6;
                s->time = 0;
                set_task_callback(obj, func_002596E0);
                set_task_callback(s->owner, func_00259040);
                if (r->node) {
                    collect_render_node_graph(r->node, 1);
                }
                r->node = 0;
                context = res->context;
                D_004282F8 = context;
                D_00428300 = 0x04000000;
                D_004282FC = 0;
                set_resource_translation_context(context, 0x04000000);
                D_00427EB8 = 0;
                id = 0x3e;
                key = find_character_animation_scale_key_index(s->keys[0]);
                r->node = build_render_node_from_source(res->source->table[(key & 1) + id], 0.0f);
            } else {
                if (s->state != 4) {
                    s->state = 3;
                }
                s->time = 0;
                s->b = 0;
                s->c = 0;
                s->a = 0;
                callback((Node *)obj, func_002597D0);
                set_task_callback(s->owner, func_002590A0);
                if (r->node) {
                    collect_render_node_graph(r->node, 1);
                }
                r->node = 0;
                if (r->anim) {
                    collect_render_node_graph(r->anim, 1);
                }
                r->anim = 0;
                context = res->context;
                D_004282F8 = context;
                D_00428300 = 0x04000000;
                D_004282FC = 0;
                set_resource_translation_context(context, 0x04000000);
                D_00427EB8 = 0;
                id = 0x30;
                key = find_character_animation_scale_key_index(s->keys[0]);
                r->node = build_render_node_from_source(res->source->table[(key & 1) + id], 0.0f);
                set_render_record_value(r->node, 1, 0.0f);
                func_00258E20(s);
                update_render_animation_node(r->node);
            }
        }
    }
}
