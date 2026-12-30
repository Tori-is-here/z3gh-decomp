#include "m2c_prelude.h"
#include "ordered_resource_record.h"
#include <stddef.h>
#include "vu_inline.h"
typedef union {u128 alignment;f32 f[4];} Vector;
typedef struct {
    const void *position;
    u8 reserve[0x1c];
    s16 index,table_slot;
} SceneSpawnArg;
typedef struct {
    u8 reserve[8];
    void (*render)(u8 *);
    void (*retire)(void *);
    OrderedResourceRecord *record;
    u8 reserve14[0xc];
    Vector positions;
    u8 reserve30[0x10];
    OrderedResourceDescriptorRoot *resource;
    s32 reserve44;
    u32 bank;
    u8 reserve4c[0x24];
} SceneSpawn;
typedef struct {s32 side,bone,end;f32 time;} Timer;
extern SceneSpawn *func_00217720(s32,s64);
extern void func_00214940(u8 *);
extern void func_00214B00(void *);
extern void *memset_00125858(void *,s32,u32);
extern void retire_tcb_record(void *);
extern u32 advance_pseudorandom_state(s32);
extern OrderedResourceDescriptorRoot **D_004279D4;
extern u8 *D_00428160;
extern s8 D_00428074;
static inline void spawn_effect(SceneSpawnArg *arg) {
    SceneSpawn *node=func_00217720(-1,0x10);
    s32 index=arg->index;
    if(node) {
        void *dest;
        OrderedResourceDescriptorRoot *resource;
        node->render=func_00214940;
        node->retire=func_00214B00;
        dest=&node->positions;
        memset_00125858(dest,0,0x50);
        resource=D_004279D4[index];
        if(resource) node->record=create_ordered_resource_record_with_children(resource,0x04000002,0);
        if(node->record) {
            const void *src=arg->position;
            /* VU0 macro code */
            asm volatile { lqc2 vf1,0(src)
                           sqc2 vf1,0(dest) }
            *(OrderedResourceDescriptorRoot **)((u8 *)dest+0x20)=D_004279D4[(s32)arg->table_slot];
            *(u32 *)((u8 *)dest+0x28)=0x03001000u+(u32)(s32)arg->table_slot*32u;
        }
    }
}
extern void func_00218B60(SceneSpawnArg *);
static inline f32 frame_step(void) { if (D_00428160 != 0) { return *((f32 *) (D_00428160 + 0x8930)); } return (D_00428074 != 3) ? 1.0f : 1.2f; }
extern void func_00218B60(SceneSpawnArg *);
void func_00218E00(u8 *task)
{
    Timer *timer = (Timer *)(task + 0x30);
    s32 paused;
    if (D_00428160)
        paused = *((s32 *)(D_00428160 + 0x892c));
    else
        paused = 0;
    if (paused == 0) {
        u8 *actor = D_00428160 + timer->side * 0x2030 + 0x830;
        f32 scaled;
        f32 step;
        step = frame_step();
        scaled = *((f32 *)(actor + 0xc9c)) * step;
        if (timer->time < timer->end) {
            f32 random = (advance_pseudorandom_state(4) & 0xfu) / 15.0f;
            if (timer->time < 10.0f && random < 0.5f || !(timer->time < 10.0f) && random < 0.35f) {
                SceneSpawnArg args;
                Vector position;
                vu_copy(&position, actor + timer->bone * 0x10 + 0x650);
                args.position = &position;
                args.index = 0xe;
                args.table_slot = 0;
                func_00218B60(&args);
            }
            timer->time += scaled;
        } else {
            retire_tcb_record(task);
            ((void **)(((u8 *)D_004279D4) + 0x188))[timer->side] = 0;
            return;
        }
    }
}
