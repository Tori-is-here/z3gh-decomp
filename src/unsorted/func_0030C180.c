#include "m2c_prelude.h"
#include "vu_inline.h"
typedef union {u128 aligned;f32 lane[4];} ResultsVector;
typedef struct Timeline Timeline;
typedef struct {u8 header[0x14];void **graphs;u8 pad18[4];Timeline **timelines;} ResultsArchive;
typedef struct {u8 header[0x30];f32 x,y;} ResultsPanel;
typedef struct {s32 animation;u8 pad04[4];s32 tick;u8 pad0C[8];} ResultsTrack;
typedef struct {s32 animation;u8 pad04[4];s32 tick;u8 pad0C[0x24];} GraphTrack;
typedef struct {u8 pad00[6];u8 enabled;u8 pad07[0xD];} ResultsOption;
typedef struct {
    u8 prefix[0x24];u8 *texture;u8 bytes28[8];ResultsArchive *archive;u8 bytes34[0x10];ResultsPanel *panel;u8 pad48[0x34];ResultsTrack first;u8 pad90[0x4C];ResultsTrack second;u8 padF0[0xAC];GraphTrack graphs[4];u8 pad25C[0x90];ResultsOption options[32];
} ResultsScene;
extern ResultsScene *D_00428554;
extern const ResultsVector D_00411CE0;
extern f32 D_0042803C;
extern const void *D_004282F8;
extern u32 D_004282FC,D_00428300,D_00427EB8;
extern s8 D_00584B92[];
extern void set_resource_translation_context(const void *,u32);
extern void queue_zbuf_register_update(s32,s32);
extern void push_render_state_record(const void *),load_default_render_state_record(const void *),pop_render_state_record(void);
extern void apply_render_position_vector(const ResultsVector *);
extern void prepare_and_render_timeline_record(Timeline *,f32);
extern void build_and_dispatch_render_records_from_source_graph(void *,f32,s32);
extern void func_0030A8F0(void),func_0030A160(s32),func_00309150(s32),func_003092B0(s32),func_00309A10(ResultsOption *),func_00309840(void);
extern void func_0030A8F0();
void func_0030C180(void)
{
    ResultsVector offset;
    ResultsArchive *archive;
    ResultsArchive *graph_archive;
    u8 *texture;
    const f32 *panel_y;
    ResultsTrack *clock;
    GraphTrack *g;
    s32 i;
    archive = D_00428554->archive;
    texture = D_00428554->texture;
    panel_y = &D_00428554->panel->y;
    offset.lane[0] = D_00428554->panel->x;
    offset.lane[1] = *panel_y;
    offset.lane[2] = 0.0f;
    vu_negate(&offset, &offset);
    D_004282F8 = texture;
    D_00428300 = 0x11405000;
    D_004282FC = 0;
    set_resource_translation_context(texture, 0x11405000);
    D_00427EB8 = 0;
    queue_zbuf_register_update(0, 1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    apply_render_position_vector(&D_00411CE0);
    clock = &D_00428554->first;
    prepare_and_render_timeline_record(archive->timelines[clock->animation], clock->tick * D_0042803C);
    ++clock->tick;
    func_0030A8F0();
    clock = &D_00428554->second;
    prepare_and_render_timeline_record(archive->timelines[clock->animation], clock->tick * D_0042803C);
    ++clock->tick;
    func_0030A160(*D_00584B92);
    func_00309150(1);
    func_003092B0(1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    apply_render_position_vector(&offset);
    for (i = 0; i < 1 << *D_00584B92; i++) {
        ResultsOption *option = (ResultsOption *)(((u8 *)D_00428554) + i * 0x14 + 0x2EC);
        if (option->enabled) {
            func_00309A10(option);
        }
    }

    pop_render_state_record();
    func_00309840();
    graph_archive = D_00428554->archive;
    g = D_00428554->graphs;
    for (i = 0; i < 4; i++, g++)
        if (g->animation != 0) {
            build_and_dispatch_render_records_from_source_graph(graph_archive->graphs[g->animation],
                                                                g->tick * D_0042803C, 1);
            g->tick++;
        }

    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
}
