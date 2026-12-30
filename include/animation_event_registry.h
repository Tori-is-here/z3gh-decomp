#ifndef DBZB3_ANIMATION_EVENT_REGISTRY_H
#define DBZB3_ANIMATION_EVENT_REGISTRY_H

#include <stddef.h>
#include <stdint.h>

/* One entry in the fixed 16-slot animation event registry. The allocator
 * writes the selector and registration value; the filter and unlink routines
 * establish the +0x08/+0x0C words and +0x18/+0x1C links. Semantics of the
 * selector and registration value remain provisional. */
typedef struct AnimationEventSubscriptionRecord {
    uint16_t selector_id_00;
    uint8_t selector_value_02;
    uint8_t selector_flag_03;
    uint32_t registration_value_04;
    uint32_t filter_mask_08;
    uint32_t filter_value_0c;
    uint8_t unknown_10[8];
    struct AnimationEventSubscriptionRecord *previous_18;
    struct AnimationEventSubscriptionRecord *next_1c;
} AnimationEventSubscriptionRecord;

typedef struct AnimationEventQueryResult {
    uint16_t selector_id_00;
    uint8_t selector_value_02;
    uint8_t selector_flag_03;
} AnimationEventQueryResult;

typedef void (*AnimationEventSubscriptionQueryHandler)(
    AnimationEventQueryResult *result, int32_t registration_key);

typedef char AnimationEventSubscriptionRecord_size_is_0x20[
    (sizeof(AnimationEventSubscriptionRecord) == 0x20u) ? 1 : -1];
typedef char AnimationEventSubscriptionRecord_previous_offset_is_0x18[
    (offsetof(AnimationEventSubscriptionRecord, previous_18) == 0x18u) ? 1 : -1];
typedef char AnimationEventSubscriptionRecord_next_offset_is_0x1c[
    (offsetof(AnimationEventSubscriptionRecord, next_1c) == 0x1cu) ? 1 : -1];

/* The ring holds up to sixteen record pointers at target address 0x005405E0. */
extern volatile int32_t g_animation_event_subscription_count_old_0047067C;
extern volatile uint32_t g_animation_event_subscription_allocate_index_old_00470674;
extern volatile uint32_t g_animation_event_subscription_recycle_index_old_00470678;
extern AnimationEventSubscriptionQueryHandler
    g_animation_event_subscription_query_dispatch_table_00408518[3];

/* These adjacent list and pool objects are outside the executable's GP
 * window. Keep their address bindings named here while emitting absolute
 * references, so MWCC does not create overflowing GP-relative relocations. */
#define g_animation_event_subscription_ring_old_0058AB20 \
    (*(AnimationEventSubscriptionRecord *(*)[16])(uintptr_t)0x005405E0u)
#define g_animation_event_subscription_pool_old_0058A920 \
    (*(AnimationEventSubscriptionRecord (*)[16])(uintptr_t)0x005403E0u)
#define g_animation_event_subscription_head_old_0058A8FC \
    (*(AnimationEventSubscriptionRecord * volatile *)(uintptr_t)0x005403BCu)
#define g_animation_event_subscription_tail_old_0058A918 \
    (*(AnimationEventSubscriptionRecord * volatile *)(uintptr_t)0x005403D8u)
#define g_animation_event_subscription_begin_sentinel_old_0058A8E0 \
    (*(AnimationEventSubscriptionRecord *)(uintptr_t)0x005403A0u)
#define g_animation_event_subscription_sentinel_old_0058A900 \
    (*(AnimationEventSubscriptionRecord *)(uintptr_t)0x005403C0u)
extern AnimationEventSubscriptionRecord
    g_animation_event_subscription_begin_sentinel_symbol_old_0058A8E0;
extern AnimationEventSubscriptionRecord g_animation_event_subscription_sentinel_symbol_old_0058A900;
extern AnimationEventSubscriptionRecord
    g_animation_event_subscription_pool_symbol_old_0058A920[16];
extern AnimationEventSubscriptionRecord *
    g_animation_event_subscription_ring_symbol_old_0058AB20[16];

void unlink_and_recycle_animation_event_subscription(
    AnimationEventSubscriptionRecord *record);
void remove_animation_event_subscriptions_matching_masks(
    uint32_t subscription_mask, uint32_t event_flags, int32_t match_mode);
void allocate_animation_event_subscription(
    const uint16_t *selector, uint32_t registration_value,
    uint32_t filter_mask, uint32_t filter_value);
void *initialize_animation_event_subscription_registry(void);
void find_animation_event_subscription_selector_maxima(
    AnimationEventQueryResult *result, int32_t registration_key);
void find_minimum_animation_event_subscription_selector(
    AnimationEventQueryResult *result, int32_t registration_key);
void average_animation_event_subscription_selectors(
    AnimationEventQueryResult *result, int32_t registration_key);
void dispatch_animation_event_selector_query(
    AnimationEventQueryResult *result, int32_t registration_key,
    int32_t query_mode);

#endif
