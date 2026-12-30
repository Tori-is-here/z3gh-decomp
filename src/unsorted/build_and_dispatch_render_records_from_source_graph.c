#include "m2c_prelude.h"

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { unsigned __int128 a, b; } Pair;
typedef struct { Vec4 a; Pair pair; Vec4 d, e; } RenderStateRecord;
extern RenderStateRecord *D_004282C0;
extern s32 D_004282C8, D_004282B0;
typedef struct Record { u32 unknown_00; u32 flags; u8 unknown_08[16]; s16 mode; u8 unknown_1A[14]; f32 depth; u8 unknown_2C[0x34]; } Record;
typedef struct QueueEntry { Record *record; f32 key; } QueueEntry;
extern QueueEntry *D_004282B4;
typedef struct Node { s32 unknown_00; struct Node *next, *child; s32 unknown_0C; s32 timeline; } Node;
extern void *allocate_16byte_aligned_block(s32);
extern void build_render_record_from_timeline(s32, f32, void *);
extern void render_record_nonnegative_mode(void *), render_record_negative_mode(void *);
extern void set_render_dispatch_mode(s32);
extern void sort_render_queue_by_integer_key(void *, void *);
static inline void push_state(void)
{
    RenderStateRecord *current = D_004282C0;
    D_004282C0 = current + 1;
    current[1].a = current->a;
    current[1].pair = current->pair;
    current[1].d = current->d;
    current[1].e = current->e;
    D_004282C8++;
}
static inline void pop_state(void)
{
    D_004282C8--;
    D_004282C0--;
}
static inline void append_record(Record *record)
{
    D_004282B4[D_004282B0].record = record;
    D_004282B4[D_004282B0].key = 100.0f * record->depth;
    D_004282B0++;
}
static inline void render_queue(void)
{
    s32 i;
    if (D_004282B0 > 1)
        sort_render_queue_by_integer_key(D_004282B4, D_004282B4 + (D_004282B0 - 1));
    set_render_dispatch_mode(1);
    for (i = 0; i < D_004282B0; i++) {
        Record *record = D_004282B4[i].record;
        if (record->flags & 1) {
            if (record->mode >= 0)
                render_record_nonnegative_mode(record);
            else
                render_record_negative_mode(record);
        }
    }
    set_render_dispatch_mode(0);
    D_004282B0 = 0;
}
void build_and_dispatch_render_records_from_source_graph(Node *node, s32 render, f32 time)
{
    if (node->child)
        build_and_dispatch_render_records_from_source_graph(node->child, 0, time);
    if (node->timeline != 0) {
        Record *record;
        push_state();
        record = allocate_16byte_aligned_block(sizeof(Record));
        record->flags = 0;
        build_render_record_from_timeline(node->timeline, time, record);
        if (record->flags & 1)
            append_record(record);
    }
    if (node->next)
        build_and_dispatch_render_records_from_source_graph(node->next, 0, time);
    if (node->timeline != 0)
        pop_state();
    if (render)
        render_queue();
}
