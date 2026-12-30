#include "m2c_prelude.h"
typedef union {u128 align; f32 f[4];} Vec;
typedef struct PositiveRenderRecord {
    f32 angle;u32 flags;s32 blend;u32 clip;u8 *resource;s32 resource_flags;s16 resource_id,resource_group;u8 red,green,blue,alpha;
    Vec position; f32 x0,y0,x1,y1; f32 u0,v0,u1,v1; Vec color;
} RenderRecord;
typedef struct {u8 pad00[0x14];s32 table_offset,first_id;} Archive;
typedef struct {u8 pad00[0x10];s16 width,height;} Texture;
typedef struct {u8 pad00[0x3C];void *timeline[2];} TimelineSet;
typedef struct {u8 pad00[0x1C];TimelineSet *set;} TimelineResource;
typedef struct {u8 pad00[0x1164];Archive *archive;TimelineResource *timeline;} Scene;
typedef struct {u8 pad00[0x28];s32 mode;f32 timer;} Task;
extern Scene *D_00427A04;
extern s32 D_old_0058BB3C[],D_00427EB8,D_004282FC,D_00428300;
extern u8 *D_004282F8;
extern s32 func_0021EC70(s32);
extern void *memset_00125858(void *,s32,u32);
extern void set_resource_translation_context(u8 *,s32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void build_render_record_from_timeline(void *,void *,f32);
extern void render_record_if_active(void *);
extern void func_0021FC80(s32,f32,f32);
extern s32 D_00541884[];
void func_00228C70(const Task *task)
{
    Scene *scene = D_00427A04;
    s32 id = D_00541884[0];
    RenderRecord r;
    Archive *archive;
    Texture *tex;
    f32 width;
    f32 height;
    s32 mode;
    if (id == -1)
        return;
    memset_00125858(&r, 0, sizeof(r));
    {
        u8 *resource = (u8 *)scene->archive;
        D_004282F8 = resource;
        D_00428300 = 0x04040000;
        D_004282FC = 0;
        set_resource_translation_context(resource, 0x04040000);
    }
    D_00427EB8 = 0;
    push_render_state_record(0);
    build_render_record_from_timeline(scene->timeline->set->timeline[id & 1], &r, 0.0f);
    pop_render_state_record();
    archive = scene->archive;
    tex = (Texture *)(((u8 *)archive) +
                      ((s32 *)(archive->table_offset + ((u32)archive)))[r.resource_id - archive->first_id]);
    width = tex->width;
    height = tex->height;
    r.x0 = -width / 2.0f;
    r.u0 = 0.5f;
    r.v0 = 0.5f;
    r.x1 = width / 2.0f;
    r.y0 = -height / 2.0f;
    r.y1 = height / 2.0f;
    r.u1 = width - 0.5f;
    r.v1 = height - 0.5f;
    mode = task->mode;
    width += 15.0f;
    height += 10.0f;
    switch (mode) {
    case 0: {
        f32 scale = task->timer / 8.0f;
        func_0021FC80(1, width * scale, height * scale);
        break;
    }

    case 1:
        func_0021FC80(1, width, height);
        render_record_if_active(&r);
        break;

    case 2: {
        f32 scale = (8.0f - task->timer) / 8.0f;
        func_0021FC80(1, width * scale, height * scale);
        break;
    }
    }
}
