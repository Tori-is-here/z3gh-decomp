#include "m2c_prelude.h"

typedef struct Panel { u8 unknown_0000[0x10B0]; s32 flags; u8 unknown_10B4[0xE]; s16 index; u8 unknown_10C4[0x10]; s16 cursors[4]; s16 tops[4]; u8 unknown_10E4[0x98]; u8 *task; } Panel;
extern Panel *D_00427A04;
extern void *D_00541820[];
extern s32 D_00541894[];
extern void *D_00541898[];
extern s32 D_0054189C[];
extern void enqueue_render_graph_record(void *, s32);
extern void release_pool_block(void *);
extern void retire_tcb_record(void *);
void func_00229820(void)
{
    Panel *panel = D_00427A04;
    void **child;
    panel->flags &= ~1;
    enqueue_render_graph_record(D_00541820[0], 1);
    D_00541820[0] = 0;
    if (D_00541898[0] != 0) {
        release_pool_block(D_00541898[0]);
        D_00541898[0] = 0;
    }
    panel->cursors[panel->index] = D_00541894[0];
    panel->tops[panel->index] = D_0054189C[0];
    if (panel->task != 0) {
        child = (void **)(panel->task + 0x30);
        if (*child != 0) {
            retire_tcb_record(*child);
        }
        retire_tcb_record(panel->task);
        *child = 0;
        panel->task = 0;
    }
}
