#ifndef DBZ3_RENDER_GRAPH_POOL_H
#define DBZ3_RENDER_GRAPH_POOL_H

#include <stdint.h>

#include "render_node_graph.h"

#define DBZ3_ADDR_RENDER_GRAPH_RECORD_POOL 0x0042829Cu
#define DBZ3_ADDR_RENDER_GRAPH_RECORD_INDEX_POOL 0x004282A0u
#define DBZ3_ADDR_RENDER_GRAPH_RECORD_READ_INDEX 0x004282A4u
#define DBZ3_ADDR_RENDER_GRAPH_RECORD_WRITE_INDEX 0x004282A8u
#define DBZ3_ADDR_RENDER_GRAPH_RECORD_CAPACITY 0x004282ACu
#define DBZ3_ADDR_RENDER_GRAPH_RECORD_QUEUE_COUNT 0x004282B0u
#define DBZ3_ADDR_RENDER_GRAPH_SORT_QUEUE 0x004282B4u
#define DBZ3_ADDR_RENDER_GRAPH_STATE_POOL 0x004282B8u
#define DBZ3_ADDR_RENDER_GRAPH_STATE_INDEX_POOL 0x004282BCu
#define DBZ3_ADDR_RENDER_GRAPH_NODE_POOL 0x004282D0u
#define DBZ3_ADDR_RENDER_GRAPH_NODE_INDEX_POOL 0x004282D4u
#define DBZ3_ADDR_RENDER_GRAPH_NODE_READ_INDEX 0x004282D8u
#define DBZ3_ADDR_RENDER_GRAPH_NODE_WRITE_INDEX 0x004282DCu
#define DBZ3_ADDR_RENDER_GRAPH_NODE_CAPACITY 0x004282E0u
#define DBZ3_ADDR_RENDER_GRAPH_WORK_POOL 0x004282E4u
#define DBZ3_ADDR_RENDER_GRAPH_WORK_INDEX_POOL 0x004282E8u
#define DBZ3_ADDR_RENDER_GRAPH_WORK_READ_INDEX 0x004282ECu
#define DBZ3_ADDR_RENDER_GRAPH_WORK_WRITE_INDEX 0x004282F0u
#define DBZ3_ADDR_RENDER_GRAPH_WORK_CAPACITY 0x004282F4u
#define DBZ3_ADDR_RENDER_GRAPH_ACTIVE_HEAD 0x005418D4u
#define DBZ3_ADDR_RENDER_GRAPH_ACTIVE_SENTINEL 0x005418E0u
#define DBZ3_ADDR_RENDER_GRAPH_ACTIVE_LIST_ROOT 0x0058BB50u
#define DBZ3_ADDR_RENDER_GRAPH_ACTIVE_LIST_COUNT 0x0058BB60u
#define DBZ3_ADDR_RENDER_GRAPH_ACTIVE_LIST_AUX 0x005418F0u
#define DBZ3_ADDR_RENDER_GRAPH_ACTIVE_LIST_AUX_COUNT 0x005418F4u

typedef struct RenderActiveListEntry {
    uint32_t sort_key_00;
    uint32_t argument_04;
    uint32_t argument_08;
    uint32_t flags_0c;
    uint32_t previous_10_address;
    uint32_t next_14_address;
    uint32_t render_node_18_address;
} RenderActiveListEntry;

typedef char RenderActiveListEntry_size_is_0x1c[
    (sizeof(RenderActiveListEntry) == 0x1c) ? 1 : -1];

void *initialize_render_graph_pool_contents(void);
void allocate_render_graph_pools(int32_t record_capacity,
                                 int32_t sort_queue_capacity,
                                 int32_t state_capacity,
                                 int32_t node_capacity);
void process_render_active_list_entry(RenderActiveListEntry *entry);
void process_render_active_list_flagged_0x100(void);
void mark_render_active_entry(RenderActiveListEntry *entry,
                              uint32_t request_prepare);
void mark_render_active_entries_by_state_mask(uint32_t entry_mask,
                                              uint32_t state_mask,
                                              int32_t selection_mode,
                                              uint32_t request_prepare);
RenderActiveListEntry *enqueue_render_graph_source_by_key(
    const RenderGraphSourceNode *source, uint32_t argument_04,
    uint32_t argument_08, uint32_t sort_key);

#endif
