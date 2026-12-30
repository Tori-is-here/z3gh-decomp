#include "m2c_prelude.h"

typedef struct Screen {
    u8 unknown_00[0x58];
    void *background;
    void *title;
    void *names[2];
    void *faces[2];
    void *items[7];
} Screen;
extern void collect_render_node_graph();
void func_00313570(Screen **task)
{
    Screen *screen = *task;
    s32 i;
    s32 j;

    if (screen->background)
        collect_render_node_graph(screen->background, 1);
    if (screen->title)
        collect_render_node_graph(screen->title, 1);
    for (i = 0; i < 2; i++) {
        if (screen->names[i])
            collect_render_node_graph(screen->names[i], 1);
    }
    for (j = 0; j < 2; j++) {
        if (screen->faces[j])
            collect_render_node_graph(screen->faces[j], 1);
    }
    for (i = 0; i < 7; i++) {
        if (screen->items[i])
            collect_render_node_graph(screen->items[i], 1);
    }
}
