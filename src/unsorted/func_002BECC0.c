#include "m2c_prelude.h"
typedef struct { float x,y,z,w; } Vec4;
typedef struct { Vec4 v; Vec4 unused; } Samples;
typedef struct { u128 a, b; } DefaultPair;
typedef struct { Vec4 d, e; } DefaultTail;
typedef struct { Vec4 a; DefaultPair pair; DefaultTail tail; } DefaultRecord;
typedef struct { u128 b, c; } PushPair;
typedef struct { Vec4 a; PushPair pair; Vec4 d, e; } PushRecord;
typedef struct { Vec4 xyz; float gain[4]; u128 pending; Vec4 effect; Vec4 ending; } RenderState;
typedef union { DefaultRecord defaults; RenderState state; } StateBuffer;
typedef struct AnimationContext AnimationContext;
typedef struct RenderRecordNode { AnimationContext *context; u32 flags; s32 mask; u32 modes; f32 frame; } Node;
typedef struct { u8 pad[0x1c]; void **tracks; } Graph;
typedef struct { u8 pad[9]; Graph *graph; } Owner;
typedef struct {
  u8 pad[0x10];
  Node *nodes[15];
  Node *marker;
  u8 pad50[0x22];
  u8 selected,count,pad74,phase,old_phase;
} Record;
extern f32 D_0042803C;
extern u8 *g_mode_reset_word_004284D8;
void load_default_render_state_record(DefaultRecord *);
void push_render_state_record(const PushRecord *);
void pop_render_state_record(void);
void update_render_state_record(const void *);
void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
void sample_render_effect_scale_from_segment_chain(f32, void *, void *, s32);
void advance_render_animation_node(Node *,f32);
void collect_render_queue_records(u8 *);

void func_002BECC0(u8 *payload)
{
    Record *record = (Record *)payload;
    s16 marker_index = -1;
    u8 phase = record->phase;
    Owner *owner = (Owner *)g_mode_reset_word_004284D8;
    s32 track;
    s32 index;
    s32 draw_index;
    u8 *slots;
    Node *node;
    StateBuffer buffer;
    Samples pos;
    Samples marker;
    f32 gain;
    if (phase != record->old_phase) {
        record->old_phase = phase;
        index = 0;
        slots = (u8 *)record;
        if (index < ((s32)record->count)) {
            do {
                node = *((Node **)(slots + 0x10));
                if (node)
                    node->frame = D_0042803C;
                ++index;
                slots += 4;
            } while (index < record->count);
        }
    }
    switch (record->phase) {
    case 0:
        return;

    case 1:

    case 2:
        track = 15;
        break;

    case 3:
        track = -1;
        marker_index = 19;
        break;

    case 4:
        track = 16;
        break;

    case 5:

    case 6:
        track = 17;
        break;

    case 7:

    case 8:
        track = 21;
        break;

    case 9:
        track = -1;
        marker_index = 25;
        break;

    case 10:
        track = 22;
        break;

    case 11:
        track = 22;
        break;

    default:
        return;
    }

    draw_index = 0;
    if (draw_index < ((s32)record->count)) {
        u8 *cursor = (u8 *)record;
        s64 which = (s16)track;
        s32 off = ((s32)which) * 4;
        do {
            node = *((Node **)(cursor + 0x10));
            if (node) {
                load_default_render_state_record(&buffer.defaults);
                push_render_state_record(0);
                if (which != -1) {
                    sample_render_track_c_from_segment_chain(
                        node->frame, *((void **)(off + ((u32)owner->graph->tracks))), &pos.v, -1);
                    buffer.state.xyz.x = pos.v.x;
                    buffer.state.xyz.y = pos.v.y;
                    buffer.state.xyz.z = pos.v.z;
                    buffer.state.xyz.w = pos.v.w;
                    sample_render_track_d_from_segment_chain(
                        node->frame, *((void **)(off + ((u32)owner->graph->tracks))), buffer.state.gain, -1);
                    sample_render_effect_scale_from_segment_chain(
                        node->frame, *((void **)(off + ((u32)owner->graph->tracks))), &buffer.state.effect,
                        -1);
                }
                if (record->selected == draw_index)
                    gain = 1.0f;
                else
                    gain = 0.5f;
                buffer.state.gain[2] = gain;
                buffer.state.gain[1] = gain;
                buffer.state.gain[0] = gain;
                update_render_state_record(&buffer);
                advance_render_animation_node(node, 1.0f);
                collect_render_queue_records((u8 *)node);
                pop_render_state_record();
            }
            ++draw_index;
            cursor += 4;
        } while (draw_index < record->count);
    }
    node = record->marker;
    if (node && marker_index != -1) {
        load_default_render_state_record(&buffer.defaults);
        push_render_state_record(0);
        sample_render_track_c_from_segment_chain(0.0f, owner->graph->tracks[marker_index + record->selected],
                                                 &marker.v, -1);
        buffer.state.xyz.x = marker.v.x;
        buffer.state.xyz.y = marker.v.y;
        buffer.state.xyz.z = marker.v.z;
        buffer.state.xyz.w = marker.v.w;
        update_render_state_record(&buffer);
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
        pop_render_state_record();
    }
}
