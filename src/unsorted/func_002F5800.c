#include "m2c_prelude.h"

typedef struct Work { s32 unknown_00; void *nodes[2]; } Work;
extern Work *D_00428538;
extern u8 *g_render_data_base;
extern void collect_render_node_graph(void *, s32);
extern void reset_character_audio_resource_request_state(void *);
void func_002F5800(void)
{
    Work *work = D_00428538;
    u8 *scene = g_render_data_base;
    s32 i;
    if (work != 0) {
        for (i = 0; i < 2; i++) {
            if (work->nodes[i] != 0) {
                collect_render_node_graph(work->nodes[i], 1);
                work->nodes[i] = 0;
            }
        }
        reset_character_audio_resource_request_state(scene + 0x604);
    }
}
