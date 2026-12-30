#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef void (*FrameCallback)(tcb_record *);

struct tcb_record {
    char name[16];
    u32 match_mask, match_value;
    volatile u32 priority;
    FrameCallback frame_callback;
    FrameCallback retire_callback;
    tcb_record *previous, *next;
    u32 rest[5];
    char payload[1];
};

typedef struct FileRequest {
    s8 kind, owns_buffer;
    u8 pad02[2];
    s16 state;
    char path[0x3A];
    s32 work_option;
    u8 pad44[0x10];
    void *destination;
    struct FileRequest *newer, *older;
    u32 reserved60;
} FileRequest;

struct RenderGraphSourceNode;
struct RenderRecordNode;

typedef struct {
    u8 pad00[0x14];
    const struct RenderGraphSourceNode **roots;
    u8 pad18[4];
    s32 *tracks;
} SceneGraph;

typedef struct {
    FileRequest *graph_request, *format_request;
    SceneGraph *graph;
    u8 *format;
    tcb_record *task;
} SceneResources;

typedef struct TrackSlots {
    struct RenderRecordNode *node;
    u8 *slots[36];
    u8 pad94;
    s8 options[9];
    s16 offsets[7];
    u8 padAC[0x10];
    f32 timer;
    s16 phase;
    u16 ids[36];
} TrackSlots;

typedef struct {
    s16 settings[16];
    s16 ids[36];
} TrackDecode;

extern void release_file_request(FileRequest *, s32);
extern void relocate_resource_graph(void *);
extern s32 dispatch_registered_resource_format(u8 *);
extern void set_resource_translation_context(u8 *, s32);
extern struct RenderRecordNode *build_render_node_from_source(const struct RenderGraphSourceNode *, f32);
extern void func_002FFAE0(void *);
extern s32 func_003032B0(u8 *);
extern void func_002FF940(TrackSlots *, s16);
extern void func_002FFEE0(tcb_record *);

extern u32 D_00427EB8, D_004282FC, D_00428300;
extern u8 *D_004282F8;
extern void *D_00428550;

void func_00300030(tcb_record *task)
{
    TrackSlots *state;
    SceneResources *resources;
    typedef struct {
        u8 pad[0xC6];
        s16 ids[36];
    } IdView;
    struct {
        s16 settings[17];
        s16 ids[37];
    } decode;
    u8 *format;
    s32 i;
    resources = D_00428550;
    state = (TrackSlots *)task->rest[1];
    if (resources->format == 0) {
        if (resources->format_request->state != 3) {
            return;
        }
        resources->graph = resources->graph_request->destination;
        resources->graph_request->destination = 0;
        release_file_request(resources->graph_request, 0);
        resources->graph_request = 0;
        resources->format = resources->format_request->destination;
        resources->format_request->destination = 0;
        release_file_request(resources->format_request, 0);
        resources->format_request = 0;
        relocate_resource_graph(resources->graph);
        dispatch_registered_resource_format(resources->format);
    }
    *((s16 *)(((u8 *)state) + 0xC4)) = 1;
    *((f32 *)(((u8 *)state) + 0xC0)) = 30.0f;
    resources = D_00428550;
    format = resources->format;
    D_004282F8 = format;
    D_00428300 = 0x6000;
    D_004282FC = 0;
    set_resource_translation_context(format, 0x6000);
    D_00427EB8 = 0;
    state->node = build_render_node_from_source(resources->graph->roots[0], 0.0f);
    func_002FFAE0(state);
    decode.settings[0] = *((s8 *)(((u8 *)state) + 0x95));
    decode.settings[2] = *((s8 *)(((u8 *)state) + 0x97));
    decode.settings[3] = *((s8 *)(((u8 *)state) + 0x98));
    decode.settings[4] = *((s8 *)(((u8 *)state) + 0x99));
    decode.settings[5] = *((s8 *)(((u8 *)state) + 0x9A));
    decode.settings[6] = *((s8 *)(((u8 *)state) + 0x9B));
    decode.settings[7] = *((s8 *)(((u8 *)state) + 0x9C));
    decode.settings[8] = *((s8 *)(((u8 *)state) + 0x9D));
    decode.settings[9] = *((s8 *)(((u8 *)state) + 0x9E));
    decode.settings[10] = *((s16 *)(((u8 *)state) + 0xA0));
    decode.settings[11] = *((s16 *)(((u8 *)state) + 0xA2));
    decode.settings[12] = *((s16 *)(((u8 *)state) + 0xA4));
    decode.settings[13] = *((s16 *)(((u8 *)state) + 0xA6));
    decode.settings[14] = *((s16 *)(((u8 *)state) + 0xA8));
    decode.settings[15] = *((s16 *)(((u8 *)state) + 0xAA));
    decode.settings[16] = *((s16 *)(((u8 *)state) + 0xAC));
    func_003032B0((u8 *)(&decode));
    for (i = 0; i < 36; i++) {
        ((IdView *)state)->ids[i] = decode.ids[i];
    }

    for (i = 0; i < 36; i++) {
        func_002FF940(state, i);
    }

end:;

    task->frame_callback = (func_002FFEE0 == 0) ? (0) : (func_002FFEE0);
}
