#include "m2c_prelude.h"

typedef struct Scene {
    s32 unknown_00;
    void *background;
    void *panels[3];
    void *cursor;
    void *records[8];
} Scene;
extern void enqueue_render_graph_record();
extern void collect_render_node_graph();
void func_002F8650(Scene *scene)
{
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        if (scene->records[i]) {
            enqueue_render_graph_record(scene->records[i], 1);
            scene->records[i] = 0;
        }
    }
    if (scene->background) {
        collect_render_node_graph(scene->background, 1);
        scene->background = 0;
    }
    for (j = 0; j < 3; j++) {
        if (scene->panels[j]) {
            collect_render_node_graph(scene->panels[j], 1);
            scene->panels[j] = 0;
        }
    }
    if (scene->cursor) {
        collect_render_node_graph(scene->cursor, 1);
        scene->cursor = 0;
    }
}
