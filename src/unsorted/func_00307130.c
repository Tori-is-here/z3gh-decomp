#include "m2c_prelude.h"

typedef struct { void *timeline[0x46]; } ResultsTimelines;
typedef struct { u8 pad00[0x1C]; ResultsTimelines *timelines; } ResultsModel;
typedef struct { s32 count; s32 pad04; void *animation; } ResultsAnimationPort;
typedef struct { u8 pad00[0x30]; ResultsAnimationPort run; } ResultsAnimationOwner;
typedef struct { s32 flags[2]; s32 frame; } ResultsClock;
typedef struct ResultsTask ResultsTask;
typedef void (*ResultsCallback)(ResultsTask *);
struct ResultsTask { u8 pad00[0x1C]; ResultsCallback callback; };
typedef struct {
    u8 pad00[0x34];
    ResultsModel *model;
    u8 pad38[8];
    ResultsAnimationOwner *port;
    u8 pad44[8];
    s32 mode;
    u8 pad50[0x24];
    void *active_animation;
    u8 pad78[0x1E4];
    ResultsClock clock;
} ResultsScene;

extern ResultsScene *D_00428554;
extern s8 D_0057E940[];
extern f32 D_0042803C;
extern void func_0020B650(void *record);
extern s32 query_render_animation_mask(void *record, f32 frame);
extern void func_002A4390(void *record, f32 scale);
extern void func_00306C30(ResultsTask *);
extern void func_003070B0(ResultsTask *);

#define ANIMATION_MASK(offset) query_render_animation_mask(model->timelines->timeline[(offset) / 4], (f32)clock->frame * D_0042803C)

void func_00307130(ResultsTask *task)
{
    ResultsModel *model = D_00428554->model;
    s32 mask = -1;
    ResultsClock *clock;
    s32 overlay;

    func_0020B650(D_00428554->port->run.animation);
    clock = &D_00428554->clock;
    overlay = D_0057E940[0] == 1;
    switch (D_00428554->mode) {
    case 0:
        mask &= ANIMATION_MASK(0xD8);
        mask &= ANIMATION_MASK(0xDC);
        mask &= ANIMATION_MASK(0xE8);
        mask &= ANIMATION_MASK(0xF4);
        mask &= ANIMATION_MASK(0xF8);
        mask &= ANIMATION_MASK(0xFC);
        mask &= ANIMATION_MASK(0x100);
        mask &= ANIMATION_MASK(0x104);
        mask &= ANIMATION_MASK(0x108);
        mask &= ANIMATION_MASK(0x10C);
        mask &= ANIMATION_MASK(0x110);
        mask &= ANIMATION_MASK(0x114);
        if (overlay) {
            mask &= ANIMATION_MASK(0x34);
            mask &= ANIMATION_MASK(0x5C);
        }
        break;
    case 1:
        mask &= ANIMATION_MASK(0x94);
        mask &= ANIMATION_MASK(0x98);
        mask &= ANIMATION_MASK(0x9C);
        if (overlay) {
            mask &= ANIMATION_MASK(0xA8);
            mask &= ANIMATION_MASK(0xAC);
            mask &= ANIMATION_MASK(0xB0);
            mask &= ANIMATION_MASK(0xB4);
        }
        mask &= ANIMATION_MASK(0x88);
        if (overlay) {
            mask &= ANIMATION_MASK(0x34);
            mask &= ANIMATION_MASK(0x5C);
        }
        break;
    case 2:
        mask &= ANIMATION_MASK(0x68);
        mask &= ANIMATION_MASK(0x78);
        mask &= ANIMATION_MASK(0x7C);
        mask &= ANIMATION_MASK(0x6C);
        if (overlay) {
            mask &= ANIMATION_MASK(0x34);
            mask &= ANIMATION_MASK(0x5C);
        }
        break;
    }
    clock->frame++;
    if (D_00428554->active_animation != 0) {
        func_002A4390(D_00428554->active_animation, 1.0f);
    }
    if (mask == 0xFF) {
        D_00428554->port->run.count++;
        if (D_00428554->mode == 0) {
            task->callback = func_00306C30 == 0 ? (ResultsCallback)0 : func_00306C30;
        } else if (D_0057E940[0] == 1) {
            task->callback = func_003070B0 == 0 ? (ResultsCallback)0 : func_003070B0;
        } else {
            task->callback = func_00306C30 == 0 ? (ResultsCallback)0 : func_00306C30;
        }
    }
}

#undef ANIMATION_MASK
